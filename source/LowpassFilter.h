
#ifndef LOWPASSFILTER_H
#define LOWPASSFILTER_H

#include "SoundSource.h"
#include <vector>
#include <memory>

class LowpassFilter : public SoundSource{

public:
    
	LowpassFilter(double cutoffFrequency, double gain, double sampleRate,
                  int framesPerBuffer, std::shared_ptr<SoundSource> & inputSignal);
	
    /*SoundSource*/
    std::vector<double> const & fillBuffer(size_t length);
    void ResetVisitedStatus();
    
private:
    
    void filter(std::vector<double> const & input, size_t length);
    
	double mCutoffFrequency, mSamplePeriod, mAlpha, mRC;
    double lastOutputSample;
    double mGain;
	bool lastOutputSampleSet;
    std::shared_ptr<SoundSource> mInputSignal;
    std::vector<double> mBuffer;
    bool mVisited;
};

#endif
