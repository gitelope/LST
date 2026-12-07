// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include <LST/delay/CombFilter.hpp>
#include <cassert>
#include <cmath>

namespace lst
{

CombFilter::CombFilter (double delayTime_, double feedback, Source & inputSignal_, InterpolationStrategy is)
:delayTime (delayTime_)
,feedbackGain (feedback)
,inputSignal (inputSignal_)
,outputHistory (is)
{}

void CombFilter::Render (long long /*time*/, int samplesRequested)
{
    // y[n] = x[n] + g * y[n-d]

    assert (samplesRequested <= output.size());

    // read in buffer of input
    Buffer const & input = inputSignal.out();
    assert (input.size() == output.size());
    for (int i=0; i < samplesRequested; ++i)
    {

        // read from table, multiply by gain, and add to input
        double readLocation = writeLocation - delayInSamples;
        if (readLocation < 0) readLocation += outputHistory.size();
        assert (readLocation >= 0);
        assert (readLocation < outputHistory.size());
        output[i] = input[i] + feedbackGain * outputHistory.amplitudeViaSample(readLocation);

        // write to table
        outputHistory [writeLocation++] =  output[i];
        if (writeLocation >= outputHistory.size()) writeLocation -= outputHistory.size();
    }
}
Buffer const & CombFilter::out() const
{
    return output;
}
void CombFilter::PrepareToPlay (double sampleRate, int framesPerBuffer)
{
    assert (sampleRate > 0);

    output.resize (framesPerBuffer);

    // minimum delay time is one sample
    assert (delayTime >= 1./sampleRate);
    delayInSamples = delayTime * sampleRate;

    // prevent overlap of read and write
    // make sure delay line is big enough (assuming linear interpolation)
    outputHistory.Resize (static_cast<int> (std::ceil (delayInSamples + output.size())));
    ResetHistory();
}
void CombFilter::ResetHistory()
{
    writeLocation = 0;
    outputHistory.Reset();
}
std::vector<Source *> const & CombFilter::children()
{
    return children_;
}

} // namespace lst
