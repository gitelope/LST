
#ifndef LOWPASSFILTER_H
#define LOWPASSFILTER_H

#include "Source.h"
#include "Source2.hpp"
#include <vector>
#include <memory>

using SharedLowpass = std::shared_ptr<class LowpassFilter>;

class LowpassFilter : public Source2{

public:
    
	LowpassFilter(double cutoffFrequency, double gain,
                  SharedSource & inputSignal);
	
    /*Source ABC*/
    void Render(long long time) override;
    std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    //std::vector<SharedSource2 &> children override;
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
    long long currentTimeInSamples;
    bool prepared;
};

#endif
