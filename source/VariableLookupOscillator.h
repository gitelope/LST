
#ifndef __LST__VariableLookupOscillator__
#define __LST__VariableLookupOscillator__

#include "LookupTable.h"
#include "Source.hpp"
#include <vector>
#include <memory>

class VariableLookupOscillator : public Source{
    
public:
    
    VariableLookupOscillator(Source * gain,
                      Source * freq,
                      LookupTable * table);
    
    //Source
    void Render(long long time) override;
	std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    //end Source
    
    void SetAmpSource(Source * amp);
    void SetFrequencySource(Source * freq);
    
private:
    
    void LookupBuffer(std::vector<double> const & gain, std::vector<double> const & freq);
    void incrementPhaseASample(double frequency);
    void incrementPhase(double increment);
    void SetSampleRate(double sampleRate);
    void ResetHistory();

    double frameRate, phase;
    Source * gain;
    Source * frequency;
    
    LookupTable * table;
    std::vector<double> buffer;
};

#endif
