
#include <LST/delay/FeedbackDelayNetwork.hpp>
#include <cassert>
#include <cmath>

namespace lst
{

FeedbackDelayNetwork::FeedbackDelayNetwork (Source & inputSignal,
                                            Buffer const & inputGains,
                                            Buffer const & delayTimes,
                                            std::vector<Buffer> const & feedbackMatrix,
                                            Buffer const & delayMixdownGains,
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
delayHistories (static_cast<size_t>(delayTimes.size()), interpolationStrategy),
writeLocations (static_cast<size_t>(delayTimes.size()), 0)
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
            const size_t d_size = static_cast<size_t>(d);

            // minimum delay time is one sample
            assert (delayTimes[d] >= 1./sampleRate);
            const double delayTimeInSamples = sampleRate * delayTimes[d];

            // compute readLocation from write location
            // and delay time
            double readLocation = writeLocations[d_size] - delayTimeInSamples;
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
            const size_t d_size = static_cast<size_t>(d);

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
    for (int i=0; i < delayTimes.size(); ++i)
    {
        const auto i_size = static_cast<size_t>(i);
        delayHistories[i_size].Resize (static_cast<int> (std::ceil (delayTimes[i] * sampleRate + output.size())));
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
std::vector<Source *> const & FeedbackDelayNetwork::children()
{
    return children_;
}

} // namespace lst
