
#ifndef HIGHPASSFILTER_H
#define HIGHPASSFILTER_H

#include "Source.h"
#include <memory>

class HighpassFilter : public Source{
    
public:
	HighpassFilter(double cutoff_frequency, double gain,
                   double sample_rate, std::size_t framesPerBuffer,
                   std::shared_ptr<Source> & inputSignal);
	
    //Source
    std::vector<double> const & out();
    void ResetVisitedStatus();
    
private:
    void filter(std::vector<double> const & input);
    
    double cutoffFrequency, gain, samplePeriod, RC, alpha;
    double lastInputSample, lastOutputSample;
    bool lastSamplesSet = false;
    std::shared_ptr<Source> inputSignal;
    std::vector<double> buffer;
    bool alreadyVisited = false;
};

#endif
