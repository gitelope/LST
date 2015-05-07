
#ifndef HIGHPASSFILTER_H
#define HIGHPASSFILTER_H

#include "Source.h"
#include <memory>

class HighpassFilter : public Source{
    
public:
	HighpassFilter(double cutoff_frequency, double gain,
                   double sample_rate, std::size_t framesPerBuffer,
                   SharedSource & inputSignal);
	
    //Source
    std::vector<double> const & out() override;
    void ResetVisitedStatus() override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    //end Source
    
private:
    void filter(std::vector<double> const & input);
    
    double cutoffFrequency, gain, samplePeriod, RC, alpha;
    double lastInputSample, lastOutputSample;
    bool lastSamplesSet = false;
    SharedSource inputSignal;
    std::vector<double> buffer;
    bool alreadyVisited = false;
};

#endif
