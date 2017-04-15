
#ifndef HIGHPASSFILTER_H
#define HIGHPASSFILTER_H

#include "Source.h"
#include "Source2.hpp"
#include <memory>

using SharedHighpass = std::shared_ptr<class HighpassFilter>;

class HighpassFilter : public Source2 {

public:
    
	HighpassFilter(double cutoffFrequency, double gain, SharedSource & inputSignal);
	
    //Source
    void Render(long long time) override;
    std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    //end Source
    
private:

    void filter(std::vector<double> const & input);
    void SetSampleRate(double);

    double gain, RC, alpha;
    double sampleRate;
    double lastInputSample, lastOutputSample;
    
    long long currentTimeInSamples;

    SharedSource inputSignal;
    std::vector<double> buffer;
    bool lastSamplesSet, prepared;
};

#endif
