
#ifndef LOWPASSFILTER_H
#define LOWPASSFILTER_H

#include "Source.h"
#include <vector>
#include <memory>

using SharedLowpass = std::shared_ptr<class LowpassFilter>;

class LowpassFilter : public Source{

public:
    
	LowpassFilter(double cutoffFrequency, double gain,
                  SharedSource & inputSignal);
	
    /*Source ABC*/
    std::vector<double> const & out( unsigned long long int time ) override;
    void ResetVisitedStatus() override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    /*end Source*/
    
private:
    
    void filter(std::vector<double> const & input);
    void SetSampleRate(double sampleRate);
    
    double RC, alpha, gain;
    double sampleRate;
	
    double lastOutputSample;
    bool lastOutputSampleSet;
    
    SharedSource inputSignal;
    
    std::vector<double> buffer;
    bool alreadyVisited, prepared;
};

#endif
