
#ifndef __LST__FeedbackDelayNetwork__
#define __LST__FeedbackDelayNetwork__

#include <iostream>
#include <memory>
#include "Source.h"
#include "Mixer.h"
#include "Delay.h"
#include "Add.h"

/// a feedback delay network

using SharedFeedbackDelayNetwork = std::shared_ptr<class FDN>;

class FDN : public Source{
public:
    FDN(std::vector<double> const & delayTimes, double feedbackGain, std::vector<std::vector<double>> const & feedbackMatrix, double wetDryMix, SharedSource & input);
    //void RegisterInput(SharedSource & input);
    
    //Source interface
    std::vector<double> const & out(unsigned long long int time) override;
    void ResetVisitedStatus() override;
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

    bool alreadyVisited, prepared;
    double masterGain, sampleRate, feedbackGain;
    
    void SetFeedback(double gain);
};

#endif /* defined(__LST__FeedbackDelayNetwork__) */
