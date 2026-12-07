// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef LST_VariableChorus_hpp
#define LST_VariableChorus_hpp

#include <LST/delay/RingBuffer.hpp>
#include <LST/delay/VariableChorusTap.hpp>
#include <LST/filters/Butterworth/ButterworthLowpass.hpp>
#include <LST/math/VariableMixer.hpp>
#include <LST/sampling/LookupTable.hpp>

#include <list>

namespace lst
{

// Note: Depth is the amplitude of the modulating LFO.
// Therefore the range in delay time, in this context,
// is **NOT** equal to the depth;
// It is equal to twice the depth.

class VariableChorus : public Source
{
public:

    VariableChorus (Source & input,
                    Source & dryGain,
                    Source & masterGain,
                    int defaultWavetableSize, InterpolationStrategy defaultSineTableInterpolation,
                    InterpolationStrategy inputHistoryInterpolation, bool antialiasing);

    // Call before PrepareToPlay(), which is when the anti-aliasing filter and
    // ring buffer are set up from the max values described below. A tap added
    // afterwards isn't accounted for by either, and isn't in GraphManager's
    // schedule, so it is never prepared or rendered. To vary the number of
    // voices while running, create the maximum number of taps up front, with
    // max values covering the full range of each parameter, and set the
    // unused taps' gains to 0.
    //
    // max depth and max rate are needed to calculate max relative frequency
    // in order to set the cutoff for the (lowpass) anti-aliasing filter on
    // the input. max depth and max base delay are used to request max delay
    // needed from the ring buffer.
    void CreateNewTap (Source & gain,
                       Source & baseDelay /*seconds*/,
                       Source & depth /*seconds*/,
                       Source & modulationRate /*Hz*/,
                       double maxBaseDelay,
                       double maxDepth,
                       double maxRate);

    // Like CreateNewTap, with the same rules, but allows the user to pass in
    // a custom waveform.
    //
    // Additionally, any waveform with a steeper max slope than a sinusoid,
    // like say a sinusoid with overtones, can alias.
    // Triangles are okay with a max slope of 4 compared to sine's 2pi.
    // A waveform with jumps like a square and sawtooth will produce clicks.
    void CreateNewTapWithWaveform (Source & gain,
                                   Source & baseDelay /*seconds*/,
                                   Source & depth /*seconds*/,
                                   Source & modulationRate /*Hz*/,
                                   LookupTable & waveform,
                                   double maxBaseDelay,
                                   double maxDepth,
                                   double maxRate);

    // Call before PrepareToPlay() to replace default values.
    // May throw std::invalid_argument.
    void SetAntialiasingFilterParameters (double bandedge_attenuation_dB,
                                          double stopband_attenuation_dB,
                                          double minimum_f_edge_over_f_stop /*controls transition bandwidth, which will likely end up narrower*/);

    // Source interface
    void Render (long long time, int samplesRequested) override;
    Buffer const & out() const override;
    void PrepareToPlay (double sampleRate, int framesPerBuffer) override;
    std::vector<Source *> const & children() override;
    // end Source

private:

    void ResetHistory ();
    void InitializeAntialiasingFilter ();

    ButterworthLowpass antiAliasingFilter;
    bool antialiasingEnabled {false};
    VariableMixer mixer;
    std::list<VariableChorusTap> chorusTaps; // Won't invalidate external iterators or references when adding new elements like vector.
    RingBuffer ringBuffer;
    LookupTable sineTable; // used as default wave table when not supplied by client.

    double maxDepthTimesRate {0};
    double sampleRate {0};

    // anti-aliasing LPF parameters
    // (consider allowing these defaults to be replaced by user)
    double bandedge_attenuation_dB {-1};
    double stopband_attenuation_dB {-90};
    // Controls transition bandwidth (between bandedge and stopband frequencies).
    // Will likely end up higher (when fractional order is rounded up):
    double minimum_f_edge_over_f_stop {0.79};

    std::vector<Source *> children_ {&mixer};
};

} // namespace lst
#endif
