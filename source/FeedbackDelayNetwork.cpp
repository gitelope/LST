
#include "FeedbackDelayNetwork.hpp"
#include <cassert>

FeedbackDelayNetwork::FeedbackDelayNetwork(std::vector<double> const & delayTimes, double feedbackGain, std::vector<std::vector<double>> const & feedbackMatrix, double wetDryMix, SharedSource & input)
:
outputMix(1.),
wetMix(std::make_shared<Mixer>(1./delayTimes.size())),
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
        delays.push_back(std::make_shared<Delay>(eachDelayTime));
    }

    //connect Delays to output Mixer
    for( auto & eachDelay : delays )
    {
        auto delayUpcast = SharedSource(eachDelay);
        wetMix->AddSource(delayUpcast,1.);
    }

    //create feedback Mixers and connect Delays
    for( auto const & eachRow : feedbackMatrix )
    {
        auto mixer = std::make_shared<Mixer>(feedbackGain);
        std::size_t i = 0;
        for( auto const & gain : eachRow )
        {
            auto delayUpcast = SharedSource(delays[i++]);
            mixer->AddSource(delayUpcast, gain);
        }
        feedbackMixers.push_back(mixer);
    }

    //create adders
    for(auto & eachFeedbackMixer : feedbackMixers)
    {
        auto mixerUpcast = SharedSource(eachFeedbackMixer);
        adders.push_back(std::make_shared<Add>(soundSource,mixerUpcast));
    }

    //register adders as inputs to the Delays
    size_t i = 0;
    for( auto & eachDelay : delays )
    {
        auto adderUpcast = SharedSource(adders[i++]);
        eachDelay->SetInput(adderUpcast);
    }

    //wet/dry mix
    outputMix.AddSource(soundSource, 1. - wetDryMix);
    auto wetMixUpcast = SharedSource(wetMix);
    outputMix.AddSource(wetMixUpcast, wetDryMix);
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
    const size_t length = delays.size() + feedbackMixers.size() + adders.size() + 3;
    auto result = std::vector<Source *>(length);
    size_t i = 0;
    for(auto const & eachDelay : delays)
    {
        result[i++] = eachDelay.get();
    }
    for(auto const & eachFeedbackMixer : feedbackMixers)
    {
        result[i++] = eachFeedbackMixer.get();
    }
    for(auto const & eachAdder : adders)
    {
        result[i++] = eachAdder.get();
    }
    result[i++] = &outputMix;
    result[i++] = wetMix.get();
    result[i++] = soundSource.get();

    return result;
}
void FeedbackDelayNetwork::SetFeedback(double gain)
{
    assert(0 <= gain); assert(gain <= 1);
    feedbackGain = gain;
    for(auto & eachMixer : feedbackMixers)
    {
        eachMixer->SetMasterGain(feedbackGain);
    }
    //set master gain of all feedback mixers to this value
}
/*
 void FeedbackDelayNetwork::RegisterInput(SharedSource & input){
 assert( input != nullptr);
 soundSource = input;
 }
*/