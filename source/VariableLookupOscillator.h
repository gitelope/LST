
#ifndef __LST__VariableLookupOscillator__
#define __LST__VariableLookupOscillator__

#include "LookupTable.h"
#include "Source.h"
#include <vector>
#include <memory>

using SharedVariableLookupOscillator = std::shared_ptr<class VariableLookupOscillator>;

class VariableLookupOscillator : public Source{
    
public:
    
    VariableLookupOscillator(SharedSource & amp,
                      SharedSource & freq,
                      SharedLookupTable & table);
    
    //Source
    std::vector<double> const & out(unsigned long long int time) override;
    void ResetVisitedStatus() override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    //end Source
    
    void SetAmpSource(SharedSource & amp);
    void SetFrequencySource(SharedSource & freq);
    
private:
    
    void LookupBuffer(std::vector<double> const & gain, std::vector<double> const & freq);
    void incrementPhaseASample(double frequency);
    void incrementPhase(double increment);
    void SetSampleRate(double sampleRate);
    void ResetHistory();

    double frameRate, phase;
    SharedSource gain;
    SharedSource frequency;
    
    SharedLookupTable table;
    std::vector<double> buffer;
    bool alreadyVisited, prepared;
};

#endif /* defined(__LST__VariableLookupOscillator__) */
