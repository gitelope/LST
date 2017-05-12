
#ifndef FeedbackDelayNetwork_hpp
#define FeedbackDelayNetwork_hpp

#include <iostream>
#include <memory>
#include <vector>

#include "Source.hpp"
#include "Add.h"
#include "Delay.h"
#include "Mixer.h"

using FDN = class FeedbackDelayNetwork;
using SharedFeedbackDelayNetwork = std::shared_ptr<class FeedbackDelayNetwork>;
using SharedFDN = std::shared_ptr<class FeedbackDelayNetwork>;

class FeedbackDelayNetwork : public Source {

public:
    FeedbackDelayNetwork(std::vector<double> const & delayTimes, double feedbackGain, std::vector<std::vector<double>> const & feedbackMatrix, double wetDryMix, SharedSource & input);
    //void RegisterInput(SharedSource & input);
    
    //Source interface
    void Render(long long time) override;
    std::vector<double> out() const override;
    void PrepareToPlay(double frameRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    //end Source interface

private:

    // not a good idea while children returns shared_ptr
    Mixer outputMix;

    std::vector<SharedDelay> delays;
    std::vector<SharedMixer> feedbackMixers;
    SharedMixer wetMix;
    std::vector<SharedAdd> adders;

    SharedSource soundSource;

    std::vector<double> output;

    double masterGain, feedbackGain;

    void SetFeedback(double gain);
};

#endif
