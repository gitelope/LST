
#ifndef FeedbackDelayNetwork_hpp
#define FeedbackDelayNetwork_hpp

#include <iostream>
#include <memory>
#include <vector>

#include "Source.h"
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
    std::vector<double> out(long long time) override;
    void PrepareToPlay(double frameRate, std::size_t framesPerBuffer) override;
    //end Source interface
private:

    std::vector<SharedDelay> delays;
    std::vector<SharedMixer> feedbackMixers;
    SharedMixer wetMix;
    SharedMixer outputMix; //the output mix
    std::vector<SharedAdd> adders;
    
    SharedSource soundSource;

    std::vector<double> output;

    long long currentTimeInSamples;
    bool prepared;
    double masterGain, sampleRate, feedbackGain;
    
    void SetFeedback(double gain);
};

#endif
