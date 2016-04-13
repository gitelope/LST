
#ifndef VARIABLEHIGHPASSFILTER_H
#define VARIABLEHIGHPASSFILTER_H

#include "Source.h"
#include <memory>

using SharedVariableHighpass = std::shared_ptr<class VariableHighpassFilter>;

class VariableHighpassFilter : public Source{
public:
    
    VariableHighpassFilter(SharedSource & cutoffFrequency,
                           double gain,
                           SharedSource & inputSignal);
    
    //Source
    std::vector<double> const & out(unsigned long long int time) override;
    void ResetVisitedStatus() override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    //end Source
    
private:
    
    void filter(std::vector<double> const & input, std::vector<double> const & cutoffFrequency);
    void SetSampleRate(double);
    
    double gain;
    double sampleRate;
    double lastInputSample, lastOutputSample;
    
    SharedSource inputSignal;
    SharedSource cutoffFrequency;
    std::vector<double> buffer;
    bool lastSamplesSet, alreadyVisited, prepared;
};

#endif
