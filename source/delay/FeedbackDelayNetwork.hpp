
#ifndef FeedbackDelayNetwork_hpp
#define FeedbackDelayNetwork_hpp

#include <iostream>
#include <memory>
#include <vector>

#include "Source.hpp"
#include "LookupTable.hpp"
#include "Add.hpp"
#include "Gain.hpp"
#include "Delay.hpp"
#include "Mixer.hpp"

using FDN = class FeedbackDelayNetwork;

class FeedbackDelayNetwork : public Source {

public:

    FeedbackDelayNetwork(Source & inputSignal, std::vector<double> const & inputGains, std::vector<double> const & delayTimes, std::vector<std::vector<double>> const & feedbackMatrix, std::vector<double> const & delayMixdownGains, double wetDryMix, double masterGain, InterpolationStrategy interpolationStrategy);
    
    //Source interface
    void Render(long long time) override;
    std::vector<double> out() const override;
    void PrepareToPlay(double frameRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    //end Source interface

private:

    void ResetHistory();
    
    Source & inputSignal;
    std::vector<double> inputGains;
    std::vector<double> delayTimes;
    std::vector<double> delayOutputs;
    std::vector<std::vector<double>> feedbackMatrix;
    std::vector<double> delayMixdownGains;
    double wetDryMix;
    double masterGain;
    std::vector<double> output;
    
    double sampleRate;
    std::vector<LookupTable> delayHistories; // init in P2P
    std::vector<std::size_t> writeLocations; // in samples
};

#endif
