// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include <LST/delay/AllPass.hpp>
#include <cassert>
#include <cmath>

namespace lst
{

AllPass::AllPass (double delayTime_,
                  double feedbackGain_,
                  Source & inputSignal_,
                  InterpolationStrategy interpolation)
:delayTime (delayTime_)
,feedbackGain (feedbackGain_)
,inputSignal (inputSignal_)
,outputHistory (interpolation)
,interpolationStrategy (interpolation)
{}

void AllPass::Render (long long /*time*/, int samplesRequested)
{
    assert (samplesRequested <= output.size());
    const double h = 1 - feedbackGain*feedbackGain;

    // read in buffer of input
    Buffer const & input = inputSignal.out();
    assert (input.size() == output.size());
    for(int i=0; i<samplesRequested; ++i)
    {
        // read from table, multiply by gain, and add to input
        double readLocation = writeLocation - tapLengthInSamples;
        if (readLocation < 0) readLocation += outputHistory.size();
        assert(readLocation >= 0);
        assert(readLocation < outputHistory.size());

        const double delayOut = outputHistory.amplitudeViaSample (readLocation);

        output[i] = -feedbackGain * input[i] + h * delayOut;

        // write to table
        outputHistory [writeLocation++] = feedbackGain * delayOut + input[i];
        if (writeLocation >= outputHistory.size()) writeLocation -= outputHistory.size();
    }
}

Buffer const & AllPass::out() const
{
    return output;
}
void AllPass::PrepareToPlay (double sampleRate, int framesPerBuffer)
{
    tapLengthInSamples = delayTime * sampleRate;

    // Minimum delay time is one sample.
    assert (sampleRate > 0);
    assert (delayTime >= 1./sampleRate);
    output.resize (framesPerBuffer);

    // Prevent overlap of read and write.
    // Make sure delay line is big enough (assuming linear interpolation).
    // Will need to add support for other strategies.
    assert (interpolationStrategy == InterpolationStrategy::linear);
    if (interpolationStrategy == InterpolationStrategy::linear)
    {
        outputHistory.Resize (static_cast<int> (std::ceil (tapLengthInSamples + output.size())));
    }
    ResetHistory();
}
void AllPass::ResetHistory()
{
    writeLocation = 0;
    outputHistory.Reset();
}
std::vector<Source *> const & AllPass::children()
{
    return children_;
}

} // namespace lst
