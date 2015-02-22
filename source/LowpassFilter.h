
#ifndef LOWPASSFILTER_H
#define LOWPASSFILTER_H

#include "Source.h"
#include <vector>
#include <memory>

class LowpassFilter : public Source{

public:
    
	LowpassFilter(double cutoffFrequency, double gain,
                  double sampleRate, std::size_t framesPerBuffer,
                  std::shared_ptr<Source> & inputSignal);
	
    /*Source ABC*/
    std::vector<double> const & out();
    void ResetVisitedStatus();
    /*end Source*/
    
private:
    
    void filter(std::vector<double> const & input);
    
	double mCutoffFrequency, mSamplePeriod, mRC, mAlpha;
    double mGain;
	
    double lastOutputSample;
    bool lastOutputSampleSet;
    
    std::shared_ptr<Source> mInputSignal;
    
    std::vector<double> buffer;
    bool alreadyVisited;
};

#endif
