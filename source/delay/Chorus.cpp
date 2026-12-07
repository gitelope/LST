// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include <LST/delay/Chorus.hpp>
#include <LST/sampling/GenerateTable.hpp>
#include <cassert>
#include <stdexcept>
#include <string>

namespace lst
{

Chorus::Chorus (Source & input, double dryGain,
                int wavetableSize, InterpolationStrategy interpolationStrategy)
:mixer (1.) // master gain = 1. set dry and wet gains.
,ringBuffer (input, interpolationStrategy)
,sineTable (wavetableSize, interpolationStrategy)
{
    GenerateWavetable (WaveShape::SINE,sineTable);
    mixer.AddSource (input,dryGain);
}
Buffer const & Chorus::out() const
{
    return mixer.out();
}
void Chorus::Render (long long /*time*/, int /*samplesRequested*/)
{}
void Chorus::PrepareToPlay (double /*sampleRate*/, int /*framesPerBuffer*/)
{
    ResetHistory();
}
std::vector<Source *> const & Chorus::children()
{
    return children_;
}
void Chorus::ReserveMaximumDelayInSeconds (double seconds)
{
    ringBuffer.ReserveMaximumDelayInSeconds (seconds);
}
void Chorus::CreateNewTap (double gain, double baseDelay/*seconds*/,
                           double chorusDepth/*seconds*/, double modulationFrequency/*Hz*/)
{
    if (chorusDepth > baseDelay)
        throw std::invalid_argument ("Chorus depth is greater than base delay.");

    ringBuffer.ReserveMaximumDelayInSeconds (baseDelay + chorusDepth);

    chorusTaps.emplace_back (baseDelay,
                             chorusDepth,
                             modulationFrequency,
                             sineTable,
                             ringBuffer);
    mixer.AddSource (chorusTaps.back(), gain);
}
void Chorus::CreateNewTapWithWaveform (double gain, double baseDelay/*seconds*/,
                                       double chorusDepth/*seconds*/, double modulationFrequency/*Hz*/,
                                       LookupTable & waveform)
{
    // preconditions
    assert (chorusDepth <= baseDelay);

    ringBuffer.ReserveMaximumDelayInSeconds (baseDelay + chorusDepth);

    chorusTaps.emplace_back (baseDelay,
                             chorusDepth,
                             modulationFrequency,
                             waveform,
                             ringBuffer);

    mixer.AddSource (chorusTaps.back(), gain);
}
void Chorus::ResetHistory()
{
    ringBuffer.Reset();
}
std::string Chorus::serialized() const
{
    std::string output {"Chorus\n"};
    std::size_t i {0};
    for (auto const & eachTap : chorusTaps)
    {
        output.append (std::to_string (i++) + " ");
        output.append (eachTap.serialized());
    }
    return output;
}

} // namespace lst
