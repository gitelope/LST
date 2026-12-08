// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include <LST/delay/FeedbackDelayNetwork.hpp>
#include <cassert>
#include <cmath>

namespace lst
{

FeedbackDelayNetwork::FeedbackDelayNetwork (Source & inputSignal_,
                                            Buffer const & inputGains_,
                                            Buffer const & delayTimes_,
                                            std::vector<Buffer> const & feedbackMatrix_,
                                            Buffer const & delayMixdownGains_,
                                            double wetDryMix_,
                                            double masterGain_,
                                            InterpolationStrategy interpolationStrategy)
:
inputSignal (inputSignal_),
inputGains (inputGains_),
delayTimes (delayTimes_),
delayOutputs (delayTimes.size()),
feedbackMatrix (feedbackMatrix_),
delayMixdownGains (delayMixdownGains_),
wetDryMix (wetDryMix_),
masterGain (masterGain_),
delayHistories (static_cast<std::size_t> (delayTimes.size()), interpolationStrategy),
writeLocations (static_cast<std::size_t> (delayTimes.size()), 0)
{
    assert (static_cast<int>(feedbackMatrix.size()) == delayTimes.size());
    assert (feedbackMatrix[0].size() == delayTimes.size());
}
void FeedbackDelayNetwork::Render (long long /*time*/, int samplesRequested)
{
    assert (samplesRequested <= output.size());

    // read in buffer of input
    Buffer const & input = inputSignal.out();
    assert (input.size() == output.size());

    // for each valid input sample supplied
    for (int n = 0; n < samplesRequested; ++n)
    {
        // for each delay, read sample from table
        for (int d = 0; d < delayTimes.size(); ++d)
        {
            const auto d_size = static_cast<std::size_t> (d);

            // minimum delay time is one sample
            assert (delayTimesInSamples[d] >= 1.);

            // compute readLocation from write location and delay time
            double readLocation = writeLocations[d_size] - delayTimesInSamples[d];
            const auto & delayHistory = delayHistories[d_size];
            if (readLocation < 0) readLocation += delayHistory.size();
            assert (readLocation >= 0);
            assert (readLocation < delayHistory.size());

            // record output from delay
            delayOutputs[d] = delayHistory.amplitudeViaSample (readLocation);
        }

        // mix down output from all the delays
        double delayMixdown = 0;
        for (int delayIndex=0; delayIndex<delayOutputs.size(); ++delayIndex)
        {
            delayMixdown += delayOutputs[delayIndex] * delayMixdownGains[delayIndex];
        }

        // output sample is delay mixdown plus
        // dry gain times input, all multiplied by
        // master gain
        output[n] = masterGain * (wetDryMix * delayMixdown + (1.-wetDryMix) * input[n]);

        assert (static_cast<int>(delayHistories.size()) == delayTimes.size());
        assert (static_cast<int>(writeLocations.size()) == delayTimes.size());
        assert (delayOutputs.size() == delayTimes.size());

        // for each delay line
        for (int d = 0; d < delayTimes.size(); ++d)
        {
            const auto d_size = static_cast<std::size_t> (d);

            // initialize sum to weighted input
            double delayInput = input[n] * inputGains[d];

            // retrieve the appropriate feedback coefficients
            auto const & feedbackBuffer = feedbackMatrix[d_size];

            // for each feedback coefficient
            assert (feedbackBuffer.size() == delayOutputs.size());
            for (int i = 0; i<feedbackBuffer.size(); ++i)
            {
                // add weighted delay output to sum
                delayInput += feedbackBuffer[i] * delayOutputs[i];
            }

            // write input sample to delay
            LookupTable & delayHistory = delayHistories[d_size];
            int & writeLocation = writeLocations[d_size];

            delayHistory [writeLocation++] = delayInput;
            if (writeLocation >= delayHistory.size()) writeLocation -= delayHistory.size();
        }
    }
}
Buffer const & FeedbackDelayNetwork::out() const
{
    return output;
}
void FeedbackDelayNetwork::PrepareToPlay (double sampleRate_, int framesPerBuffer)
{
    sampleRate = sampleRate_;
    output.resize (framesPerBuffer);

    //prevent overlap of read and write
    //make sure delay line is big enough (assuming linear interpolation)
    assert (static_cast<int>(delayHistories.size()) == delayTimes.size());
    delayTimesInSamples.resize (delayTimes.size());
    for (int i=0; i < delayTimes.size(); ++i)
    {
        const auto i_size = static_cast<std::size_t> (i);
        delayTimesInSamples[i] = sampleRate * delayTimes[i];
        delayHistories[i_size].Resize (static_cast<int> (std::ceil (delayTimesInSamples[i] + output.size())));
    }
    ResetHistory();
}
void FeedbackDelayNetwork::ResetHistory()
{
    for (std::size_t i=0; i<writeLocations.size(); ++i)
    {
        writeLocations[i] = 0;
        delayHistories[i].Reset();
    }
}
std::vector<Source *> const & FeedbackDelayNetwork::children()
{
    return children_;
}

} // namespace lst
