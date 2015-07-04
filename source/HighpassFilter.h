
#ifndef HIGHPASSFILTER_H
#define HIGHPASSFILTER_H

#include "Source.h"
#include <memory>

class HighpassFilter : public Source{
public:
    
	HighpassFilter(double cutoffFrequency, double gain,
                   double sampleRate, std::size_t framesPerBuffer,
                   SharedSource & inputSignal);
	
    //Source
    std::vector<double> const & out() override;
    void ResetVisitedStatus() override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    //end Source
    
private:

    void filter(std::vector<double> const & input);
    void SetSampleRate(double);

    double gain, RC, alpha;
    double lastInputSample, lastOutputSample;

    SharedSource inputSignal;
    std::vector<double> buffer;
    bool lastSamplesSet, alreadyVisited, prepared;
};

#endif
