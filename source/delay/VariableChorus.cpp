// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include <LST/delay/VariableChorus.hpp>
#include <LST/filters/Butterworth/ButterworthUtilities.hpp>
#include <LST/math/constants.hpp>
#include <LST/sampling/GenerateTable.hpp>
#include <cassert>
#include <stdexcept>

namespace lst
{

// Note: Depth is the amplitude of the modulating LFO.
// Therefore the range in delay time, in this context,
// is **NOT** equal to the depth;
// It is equal to twice the depth.

// The current anti-aliasing filter design assumes a sinusoidal modulator,
// which is more than enough for a triangular modulator but would be
// insufficient for waveforms with a higher maximum derivative than a sinusoid.
// It's possible to estimate the maximum derivative of any modulator
// from the max difference between neighboring samples in the wavetable, the
// number of samples in the wavetable, and the chorus depth and rate.
//
// sine:     max{R(t)} = 1 + 2 pi f d
// triangle: max{R(t)} = 1 + 4 f d

VariableChorus::VariableChorus (Source & input,
                                Source & dryGain,
                                Source & masterGain,
                                int defaultWavetableSize, InterpolationStrategy defaultSineTableInterpolation,
                                InterpolationStrategy inputHistoryInterpolation, bool antiAliasing)
:antiAliasingFilter (input) // set order and cutoff later in PrepareToPlay
,antialiasingEnabled (antiAliasing)
,mixer (masterGain)
,ringBuffer (antialiasingEnabled ? antiAliasingFilter : input, inputHistoryInterpolation)
,sineTable (defaultWavetableSize, defaultSineTableInterpolation)
{
    GenerateWavetable (WaveShape::SINE, sineTable);
    mixer.AddSource (input, dryGain);
}

void VariableChorus::SetAntialiasingFilterParameters (double bandedge_attenuation_dB_,
                                                      double stopband_attenuation_dB_,
                                                      double minimum_f_edge_over_f_stop_)
{
    if (! (bandedge_attenuation_dB_ < 0 && stopband_attenuation_dB_ < 0))
        throw std::invalid_argument ("VariableChorus, anti-aliasing: bandedge and stopband attenuations (dB) must be negative.");
    if (! (minimum_f_edge_over_f_stop_ > 0 && minimum_f_edge_over_f_stop_ < 1))
        throw std::invalid_argument ("VariableChorus, anti-aliasing: minimum_f_edge_over_f_stop must be positive and less than 1.");

    bandedge_attenuation_dB = bandedge_attenuation_dB_;
    stopband_attenuation_dB = stopband_attenuation_dB_;
    minimum_f_edge_over_f_stop = minimum_f_edge_over_f_stop_;
}

void VariableChorus::Render (long long /*time*/, int /*samplesRequested*/)
{}

Buffer const & VariableChorus::out() const
{
    return mixer.out();
}

void VariableChorus::PrepareToPlay (double sampleRate_, int /*framesPerBuffer*/)
{
    assert (sampleRate_ != 0);

    if (sampleRate_ != sampleRate)
    {
        sampleRate = sampleRate_;
        if (antialiasingEnabled) InitializeAntialiasingFilter();
    }

    ResetHistory();
}

std::vector<Source *> const & VariableChorus::children()
{
    return children_;
}

void VariableChorus::CreateNewTap (Source & gain, Source & baseDelay/*seconds*/, Source & depth/*seconds*/, Source & modulationRate/*Hz*/, double maxBaseDelay, double maxDepth, double maxRate)
{
    // use default sine for waveform
    LookupTable & waveform = sineTable;
    CreateNewTapWithWaveform (gain, baseDelay, depth, modulationRate, waveform, maxBaseDelay, maxDepth, maxRate);
}

void VariableChorus::CreateNewTapWithWaveform (Source &  gain, Source & baseDelay/*seconds*/, Source & depth/*seconds*/, Source & modulationRate/*Hz*/, LookupTable & waveform, double maxBaseDelay, double maxDepth, double maxRate)
{
    assert (sampleRate == 0 && "VariableChorus: create taps before calling PrepareToPlay()");

    chorusTaps.emplace_back(baseDelay,
                            depth,
                            modulationRate,
                            waveform,
                            ringBuffer);

    mixer.AddSource (chorusTaps.back(), gain);

    // used to set cutoff on anti-aliasing filter
    const double maxDepthTimesRate_ = maxDepth * maxRate;
    if (maxDepthTimesRate_ > maxDepthTimesRate) maxDepthTimesRate = maxDepthTimesRate_;

    ringBuffer.ReserveMaximumDelayInSeconds (maxBaseDelay + maxDepth);
}

void VariableChorus::ResetHistory()
{
    ringBuffer.Reset();
}

void VariableChorus::InitializeAntialiasingFilter()
{
    assert (bandedge_attenuation_dB < 0 && stopband_attenuation_dB < 0 &&
            "VariableChorus, anti-aliasing: bandedge and stopband attenuations (dB) must be negative.");
    assert (minimum_f_edge_over_f_stop > 0 && minimum_f_edge_over_f_stop < 1 &&
            "VariableChorus, anti-aliasing: minimum_f_edge_over_f_stop must be positive and less than 1.");

    // calculate bandstop frequency for anti-aliasing filter

    // Note: for VariableChorus, the chorus depth is the amplitude of the sinusoidal modulator.
    // The delay time is equal to base delay + modulator so the delay ranges between
    // base delay - depth and base delay + depth.
    //
    // *** Depth is therefore, in this context, equal to half the range in delay time,
    // and NOT the entire range ***

    // Let
    // D(t) be the tap delay in seconds,
    // d the chorus depth in seconds,
    // b the base delay in seconds,
    // f the modulation rate, and
    // R(t) be the relative frequency of the sound coming from the tap

    // D(t) = d sin(2*pi*f*t) + b
    // D'(t) = 2*pi*f*d cos(2*pi*f*t)
    // R(t) = 1 - D'(t)
    // = 1 - 2pifd cos(2pift)
    // max(R(t)) = max(1 - 2pifd cos(2pift))
    // = 1 + 2pi*f*d

    // calculate 1 + 2pi*f*d for each tap where
    // f is the maximum modulation rate and d the maximum depth
    // let the largest calculated R(t)_max be used to calculate filter bandstop frequency:

    // f_stop = Nyquist / R(t)_max

    // Important: The way relative frequency is calculated here only applies to sinusoidal modulators!
    // However, a triangle wave results in max{R(t)} = 1 + 4 f d, so the design is more than enough for a triangle wave.
    // For something with a higher max derivative than a sinusoid, you would need a lower stopband frequency.

    // It's possible to calculate the maximum relative frequency for any waveform:
    // max{R(t)} = 1 + N * chorus_rate * chorus_depth * max_difference
    // where N is the length of the wavetable and max_difference is the largest difference between neighboring samples.

    const double maxRelativeFrequency = 1. + 2. * pi * maxDepthTimesRate;
    const double stopbandFrequency = (sampleRate / 2.) / maxRelativeFrequency;

    // bandedge frequency will likely end up higher than this
    const double minimumBandedgeFrequency = minimum_f_edge_over_f_stop * stopbandFrequency;

    const int N = butter_LP_order (minimumBandedgeFrequency, bandedge_attenuation_dB,
                                   stopbandFrequency, stopband_attenuation_dB,
                                   sampleRate);
    const double cutoff = butter_LP_cutoff (N, stopbandFrequency, stopband_attenuation_dB, sampleRate);

    antiAliasingFilter.SetOrderAndCutoff (N, cutoff);
}

}
