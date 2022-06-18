
#ifndef LOWPASSFILTERREF_HPP
#define LOWPASSFILTERREF_HPP

#include "SourceRef.hpp"
#include <vector>
#include <memory>

//using SharedLowpassRef = std::shared_ptr<class LowpassFilterRef>;

class LowpassFilterRef : public SourceRef
{

public:
    
	LowpassFilterRef(double cutoffFrequency, double gain,
                  SourceRef & inputSignal);
	
    /*SourceRef ABC*/
    std::vector<double> const & out( long long time ) override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    /*end SourceRef*/
    
private:
    
    void filter(std::vector<double> const & input);
    void SetSampleRate(double sampleRate);
    
    double RC;
    double alpha {0};
    double gain;
    double sampleRate {0};
	
    double lastOutputSample;
    bool lastOutputSampleSet {false};
    
    SourceRef & inputSignal;
    
    std::vector<double> buffer;
    long long currentTimeInSamples {-1};
    bool prepared {false};
};

#endif
