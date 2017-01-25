
#ifndef HIGHPASSFILTER_H
#define HIGHPASSFILTER_H

#include "Source.h"
#include <memory>

using SharedHighpass = std::shared_ptr<class HighpassFilter>;

class HighpassFilter : public Source {

public:
    
	HighpassFilter(double cutoffFrequency, double gain, SharedSource & inputSignal);
	
    //Source
    std::vector<double> out(long long time) override;
    void ResetVisitedStatus() override;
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
