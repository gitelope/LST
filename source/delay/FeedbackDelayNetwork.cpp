
#include "FeedbackDelayNetwork.hpp"
#include <cassert>

namespace lst
{

FeedbackDelayNetwork::FeedbackDelayNetwork (Source & inputSignal,
                                            std::vector<double> const & inputGains,
                                            std::vector<double> const & delayTimes,
                                            std::vector<std::vector<double>> const & feedbackMatrix,
                                            std::vector<double> const & delayMixdownGains,
                                            double wetDryMix,
                                            double masterGain,
                                            InterpolationStrategy interpolationStrategy)
:
inputSignal (inputSignal),
inputGains (inputGains),
delayTimes (delayTimes),
delayOutputs (delayTimes.size()),
feedbackMatrix (feedbackMatrix),
delayMixdownGains (delayMixdownGains),
wetDryMix (wetDryMix),
masterGain (masterGain),
delayHistories (delayTimes.size(), interpolationStrategy),
writeLocations (delayTimes.size(),0)
{
    const std::size_t n = delayTimes.size();
    assert (feedbackMatrix.size() == n);
    assert (feedbackMatrix[0].size() == n);
}
void FeedbackDelayNetwork::Render (long long /*time*/, size_t samplesRequested)
{
    assert (samplesRequested <= output.size());
    //assert(delayHistories.size() == delayTimes.size());
    //assert(delayOutputs.size() == delayTimes.size());

    // read in buffer of input
    const auto input = inputSignal.out();
    assert (input.size() == output.size());

    // for each valid input sample supplied
    for (size_t n = 0; n < samplesRequested; ++n)
    {
        // for each delay, read sample from table
        for (size_t d = 0; d < delayTimes.size(); ++d)
        {
            // minimum delay time is one sample
            assert (delayTimes[d] >= 1./sampleRate);
            const double delayTimeInSamples = sampleRate * delayTimes[d];

            // compute readLocation from write location
            // and delay time
            double readLocation = writeLocations[d] - delayTimeInSamples;
            if (readLocation < 0) readLocation += delayHistories[d].size();
            assert (readLocation >= 0);
            assert (readLocation < delayHistories[d].size());

            // record output from delay
            delayOutputs[d] = delayHistories[d].amplitudeViaSample (readLocation);
        }

        // mix down output from all the delays
        double delayMixdown = 0;
        for(size_t delayIndex=0; delayIndex<delayOutputs.size(); ++delayIndex)
        {
            delayMixdown += delayOutputs[delayIndex] * delayMixdownGains[delayIndex];
        }

        // output sample is delay mixdown plus
        // dry gain times input, all multiplied by
        // master gain
        output[n] = masterGain * (wetDryMix * delayMixdown + (1.-wetDryMix) * input[n]);

        // for each delay line
        for(size_t d = 0; d < delayHistories.size(); ++d)
        {
            // initialize sum to weighted input
            double delayInput = input[n] * inputGains[d];

            // retrieve the appropriate feedback coefficients
            auto const & feedbackVector = feedbackMatrix[d];

            // for each feedback coefficient
            assert (feedbackVector.size() == delayOutputs.size());
            for (size_t i = 0; i<feedbackVector.size(); ++i)
            {
                // add weighted delay output to sum
                delayInput += feedbackVector[i] * delayOutputs[i];
            }
            // write input sample to delay
            delayHistories[d].WriteSample (writeLocations[d]++, delayInput);
            if (writeLocations[d] >= delayHistories[d].size()) writeLocations[d] -= delayHistories[d].size();
        }
    }
}
std::vector<double> FeedbackDelayNetwork::out() const
{
    return output;
}
void FeedbackDelayNetwork::PrepareToPlay (double sampleRate_, std::size_t framesPerBuffer)
{
    sampleRate = sampleRate_;
    output.resize (framesPerBuffer);

    //prevent overlap of read and write
    //make sure delay line is big enough (assuming linear interpolation)
    for (size_t i=0; i<delayHistories.size(); ++i)
    {
        delayHistories[i].Resize (static_cast<size_t> (ceil (delayTimes[i] * sampleRate + output.size())));
    }
    ResetHistory();
}
void FeedbackDelayNetwork::ResetHistory()
{
    for(size_t i=0; i<writeLocations.size(); ++i)
    {
        writeLocations[i] = 0;
        delayHistories[i].Reset();
    }
}
std::vector<Source *> FeedbackDelayNetwork::children()
{
    return {&inputSignal};
}

} // namespace lst
