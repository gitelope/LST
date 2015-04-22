
#ifndef LOWPASSFILTER_H
#define LOWPASSFILTER_H

#include "Source.h"
#include <vector>
#include <memory>
#include "BufferSizeObserver.h"

class LowpassFilter : public Source, public BufferSizeObserver{

public:
    
	LowpassFilter(double cutoffFrequency, double gain,
                  double sampleRate, std::size_t framesPerBuffer,
                  SharedSource & inputSignal);
	
    /*Source ABC*/
    std::vector<double> const & out() override;
    void ResetVisitedStatus() override;
    /*end Source*/
    
    /* BufferSizeObserver */
    void SetFramesPerBuffer(std::size_t) override;
    /* end BufferSizeObserver */
    
private:
    
    void filter(std::vector<double> const & input);
    
	double mCutoffFrequency, mSamplePeriod, mRC, mAlpha;
    double mGain;
	
    double lastOutputSample;
    bool lastOutputSampleSet;
    
    SharedSource mInputSignal;
    
    std::vector<double> buffer;
    bool alreadyVisited;
};

#endif
