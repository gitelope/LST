
#ifndef __LST__FeedbackDelayNetwork__
#define __LST__FeedbackDelayNetwork__

#include <iostream>
#include <memory>
#include "Source.h"
#include "Mixer.h"
#include "Delay.h"

class FeedbackDelayNetwork : public Source{
public:
    FeedbackDelayNetwork();
    void ResisterInput(SharedSource & input);
    
    //Source interface
    std::vector<double> const & out() override;
    void ResetVisitedStatus() override;
    void PrepareToPlay(double frameRate, std::size_t framesPerBuffer) override;
    //end Source interface
private:
    std::vector<double> output;
    std::vector<std::shared_ptr<Mixer>> feedbackMixers;
    std::shared_ptr<Mixer> outputMixer;
    std::vector<std::shared_ptr<Delay>> delayLines;
    SharedSource soundSource;
    bool alreadyVisited;
    double masterGain;
    double sampleRate;
};

#endif /* defined(__LST__FeedbackDelayNetwork__) */
