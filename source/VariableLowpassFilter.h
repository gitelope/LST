
#ifndef VARIABLELOWPASSFILTER_H
#define VARIABLELOWPASSFILTER_H

#include "Source.h"
#include "Source2.hpp"
#include <vector>
#include <memory>

using SharedVariableLowpass = std::shared_ptr<class VariableLowpassFilter>;

class VariableLowpassFilter : public Source2 {
    
public:
    
    VariableLowpassFilter(SharedSource & cutoffFrequency,
                          double gain,
                          SharedSource & inputSignal);
    
    /*Source ABC*/
    void Render(long long time) override;
    std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    /*end Source*/
    
private:
    
    void filter(std::vector<double> const & input, std::vector<double> const & cutoff);
    void SetSampleRate(double sampleRate);
    
    double gain, sampleRate, lastOutputSample;
    bool lastOutputSampleSet;
    
    SharedSource inputSignal;
    SharedSource cutoffFrequency;
    
    std::vector<double> buffer;
    long long currentTimeInSamples;
    bool prepared;
};

#endif
