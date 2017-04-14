
#ifndef LOWPASSFILTERREF_HPP
#define LOWPASSFILTERREF_HPP

#include "SourceRef.hpp"
#include <vector>
#include <memory>

using SharedLowpassRef = std::shared_ptr<class LowpassFilterRef>;

class LowpassFilterRef : public SourceRef{

public:
    
	LowpassFilterRef(double cutoffFrequency, double gain,
                  SharedSourceRef & inputSignal);
	
    /*SourceRef ABC*/
    std::vector<double> const & out( long long time ) override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    /*end SourceRef*/
    
private:
    
    void filter(std::vector<double> const & input);
    void SetSampleRate(double sampleRate);
    
    double RC, alpha, gain;
    double sampleRate;
	
    double lastOutputSample;
    bool lastOutputSampleSet;
    
    SharedSourceRef inputSignal;
    
    std::vector<double> buffer;
    long long currentTimeInSamples;
    bool prepared;
};

#endif
