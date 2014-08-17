
#ifndef HIGHPASSFILTER_H
#define HIGHPASSFILTER_H

#include "SoundSource.h"

class HighpassFilter : public SoundSource{
    
public:
	HighpassFilter(double cutoff_frequency, double sample_rate,
                   int framesPerBuffer, SoundSource & inputSignal);
	
    //SoundSource
    std::vector<double> const & fillBuffer(int length);
    void ResetVisitedStatus();
    
private:
    void filter(std::vector<double> input,int length);
    
    double cutoffFrequency, samplePeriod, RC, alpha;
    double lastInputSample, lastOutputSample;
	bool lastSamplesSet;
	SoundSource* mInputSignal;
    std::vector<double> mBuffer;
    bool mVisited;
};

#endif
