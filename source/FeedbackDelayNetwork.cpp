
#include "FeedbackDelayNetwork.hpp"
#include <cassert>

FeedbackDelayNetwork::FeedbackDelayNetwork(std::vector<double> const & delayTimes, double feedbackGain, std::vector<std::vector<double>> const & feedbackMatrix, double wetDryMix, Source * input)
:
outputMix(1.),
wetMix(1./delayTimes.size()),
soundSource(input),
masterGain(1),
feedbackGain(feedbackGain)
{
    assert(input != nullptr);
    const std::size_t n = delayTimes.size();
    assert(feedbackMatrix.size() == n);
    assert(feedbackMatrix[0].size() == n);

    //create Delays
    for( auto eachDelayTime : delayTimes )
    {
        delays.emplace_back(eachDelayTime);
    }

    //connect Delays to output Mixer
    for( auto & eachDelay : delays )
    {
        wetMix.AddSource(&eachDelay,1.);
    }

    //create feedback Mixers and connect Delays
    for( auto const & eachRow : feedbackMatrix )
    {
        feedbackMixers.emplace_back(feedbackGain);
        std::size_t i = 0;
        for( auto const & gain : eachRow )
        {
            feedbackMixers.back().AddSource(&delays[i++], gain);
        }
    }

    //create adders
    for(auto & eachFeedbackMixer : feedbackMixers)
    {
        adders.emplace_back(soundSource,&eachFeedbackMixer);
    }

    //register adders as inputs to the Delays
    size_t i = 0;
    for( auto & eachDelay : delays )
    {
        eachDelay.SetInput(&adders[i++]);
    }

    //wet/dry mix
    outputMix.AddSource(soundSource, 1. - wetDryMix);
    outputMix.AddSource(&wetMix, wetDryMix);
}
void FeedbackDelayNetwork::Render(long long time)
{
    assert(soundSource != nullptr);
    output = outputMix.out();
}
std::vector<double> FeedbackDelayNetwork::out() const
{
    return output;
}
void FeedbackDelayNetwork::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    output.resize(framesPerBuffer);
}
std::vector<Source *> FeedbackDelayNetwork::children()
{
    return {&outputMix};
}
void FeedbackDelayNetwork::SetFeedback(double gain)
{
    assert(0 <= gain); assert(gain <= 1);
    feedbackGain = gain;
    for(auto & eachMixer : feedbackMixers)
    {
        eachMixer.SetMasterGain(feedbackGain);
    }
    //set master gain of all feedback mixers to this value
}
/*
 void FeedbackDelayNetwork::RegisterInput(SharedSource & input){
 assert( input != nullptr);
 soundSource = input;
 }
*/