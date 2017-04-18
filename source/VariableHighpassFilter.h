
#ifndef VARIABLEHIGHPASSFILTER_H
#define VARIABLEHIGHPASSFILTER_H

#include "Source.hpp"
#include <memory>

using SharedVariableHighpass = std::shared_ptr<class VariableHighpassFilter>;

class VariableHighpassFilter : public Source {
public:
    
    VariableHighpassFilter(SharedSource & cutoffFrequency,
                           double gain,
                           SharedSource & inputSignal);
    
    //Source
    void Render(long long time) override;
    std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    //std::vector<Source &> children() override;
    //end Source
    
private:
    
    void filter(std::vector<double> const & input, std::vector<double> const & cutoffFrequency);
    void SetSampleRate(double);
    
    double gain, samplePeriod;

    double lastInputSample, lastOutputSample;
    bool lastSamplesSet;

    SharedSource inputSignal;
    SharedSource cutoffFrequency;

    std::vector<double> buffer;
};

#endif
