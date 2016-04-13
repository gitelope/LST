
#ifndef VARIABLELOWPASSFILTER_H
#define VARIABLELOWPASSFILTER_H

#include "Source.h"
#include <vector>
#include <memory>

using SharedVariableLowpass = std::shared_ptr<class VariableLowpassFilter>;

class VariableLowpassFilter : public Source{
    
public:
    
    VariableLowpassFilter(SharedSource & cutoffFrequency,
                          double gain,
                          SharedSource & inputSignal);
    
    /*Source ABC*/
    std::vector<double> const & out( unsigned long long int time ) override;
    void ResetVisitedStatus() override;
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
    bool alreadyVisited, prepared;
};

#endif
