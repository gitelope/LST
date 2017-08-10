
#include "FeedbackDelayNetwork.hpp"
#include <cassert>

FeedbackDelayNetwork::FeedbackDelayNetwork(Source & inputSignal, std::vector<double> const & inputGains, std::vector<double> const & delayTimes, std::vector<std::vector<double>> const & feedbackMatrix, std::vector<double> const & delayMixdownGains, double wetDryMix, double masterGain, InterpolationStrategy interpolationStrategy)
:
inputSignal(&inputSignal),
inputGains(inputGains),
delayTimes(delayTimes),
delayOutputs(delayTimes.size()),
feedbackMatrix(feedbackMatrix),
delayMixdownGains(delayMixdownGains),
wetDryMix(wetDryMix),
masterGain(masterGain),
delayHistories(delayTimes.size(), interpolationStrategy),
writeLocations(delayTimes.size(),0)
{
    const std::size_t n = delayTimes.size();
    assert(feedbackMatrix.size() == n);
    assert(feedbackMatrix[0].size() == n);
}
void FeedbackDelayNetwork::Render(long long time)
{
    // as long as inputSignal injected only via ctor, this can never happen
    assert(inputSignal != nullptr);

    //assert(delayHistories.size() == delayTimes.size());
    //assert(delayOutputs.size() == delayTimes.size());

    // read in buffer of input
    const auto input = inputSignal->out();

    // for each input sample
    for(size_t n=0; n<input.size(); ++n)
    {
        // for each delay, read sample from table
        for(size_t delayIndex=0; delayIndex<delayTimes.size(); ++delayIndex)
        {
            // minimum delay time is one sample
            assert(delayTimes[delayIndex] >= 1./sampleRate);
            const double delayTimeInSamples = sampleRate * delayTimes[delayIndex];
            
            // compute readLocation from write location
            // and delay time
            double readLocation = writeLocations[delayIndex] - delayTimeInSamples;
            if(readLocation < 0) readLocation += delayHistories[delayIndex].size();
            assert(readLocation >= 0);
            assert(readLocation < delayHistories[delayIndex].size());
            
            // record output from delay
            delayOutputs[delayIndex] = delayHistories[delayIndex].amplitudeViaSample(readLocation);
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
        for(size_t delayIndex=0; delayIndex<delayHistories.size(); ++delayIndex)
        {
            // initialize sum to weighted input
            double delayInput = input[n] * inputGains[delayIndex];
            // retrieve the appropriate feedback coefficients
            auto const & feedbackVector = feedbackMatrix[delayIndex];

            assert(feedbackVector.size() == delayOutputs.size());
            // for each feedback coefficient
            for(size_t i=0; i<feedbackVector.size(); ++i)
            {
                // add weighted delay output to sum
                delayInput += feedbackVector[i] * delayOutputs[i];
            }
            // write input sample to delay
            delayHistories[delayIndex].WriteSample(writeLocations[delayIndex]++,delayInput);
            if(writeLocations[delayIndex] >= delayHistories[delayIndex].size()) writeLocations[delayIndex] -= delayHistories[delayIndex].size();
        }
    }
    /*
    for(size_t i=0; i<delayHistories.size(); ++i)
    {
        std::cout << i << " ";
        for(size_t j=0; j<delayHistories[i].size(); ++j)
        {
            std::cout << delayHistories[i].amplitudeViaWholeNumberSample(j) << " ";
        }
        std::cout << std::endl;
    }
     */
}
std::vector<double> FeedbackDelayNetwork::out() const
{
    return output;
}
void FeedbackDelayNetwork::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    this->sampleRate = sampleRate;
    output.resize(framesPerBuffer);
    
    //prevent overlap of read and write
    //make sure delay line is big enough (assuming linear interpolation)
    for(size_t i=0; i<delayHistories.size(); ++i)
    {
        delayHistories[i].Resize(ceil(delayTimes[i]*sampleRate + output.size()));
    }
    ResetHistory();
}
void FeedbackDelayNetwork::ResetHistory()
{
    for(size_t i=0; i<writeLocations.size(); ++i)
    {
        writeLocations[i]=0;
        delayHistories[i].Reset();
    }
}
std::vector<Source *> FeedbackDelayNetwork::children()
{
    return {inputSignal};
}

