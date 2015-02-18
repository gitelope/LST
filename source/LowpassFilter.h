
#ifndef LOWPASSFILTER_H
#define LOWPASSFILTER_H

#include "SoundSource.h"
#include <vector>
#include <memory>

class LowpassFilter : public SoundSource{

public:
    
	LowpassFilter(double cutoffFrequency, double gain,
                  double sampleRate, std::size_t framesPerBuffer,
                  std::shared_ptr<SoundSource> & inputSignal);
	
    /*SoundSource ABC*/
    std::vector<double> const & out();
    void ResetVisitedStatus();
    /*end SoundSource*/
    
private:
    
    void filter(std::vector<double> const & input);
    
	double mCutoffFrequency, mSamplePeriod, mRC, mAlpha;
    double mGain;
	
    double lastOutputSample;
    bool lastOutputSampleSet;
    
    std::shared_ptr<SoundSource> mInputSignal;
    
    std::vector<double> buffer;
    bool alreadyVisited;
};

#endif
