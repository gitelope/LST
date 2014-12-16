
#ifndef HIGHPASSFILTER_H
#define HIGHPASSFILTER_H

#include "SoundSource.h"
#include <memory>

class HighpassFilter : public SoundSource{
    
public:
	HighpassFilter(double cutoff_frequency, double sample_rate,
                   int framesPerBuffer,
                   std::shared_ptr<SoundSource> & inputSignal);
	
    //SoundSource
    std::vector<double> const & fillBuffer(size_t length);
    void ResetVisitedStatus();
    
private:
    void filter(std::vector<double> const & input, size_t length);
    
    double cutoffFrequency, samplePeriod, RC, alpha;
    double lastInputSample, lastOutputSample;
	bool lastSamplesSet;
    std::shared_ptr<SoundSource> mInputSignal;
    std::vector<double> mBuffer;
    bool mVisited;
};

#endif
