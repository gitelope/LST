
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

class FeedbackDelayNetwork : public Source {

public:
    FeedbackDelayNetwork(std::vector<double> const & delayTimes, double feedbackGain, std::vector<std::vector<double>> const & feedbackMatrix, double wetDryMix, Source * input);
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

    std::vector<Delay> delays;
    std::vector<Mixer> feedbackMixers;
    Mixer wetMix;
    std::vector<Add> adders;

    Source * soundSource;

    std::vector<double> output;

    double masterGain, feedbackGain;

    void SetFeedback(double gain);
};

#endif
