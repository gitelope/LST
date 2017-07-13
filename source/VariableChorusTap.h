
#ifndef LST_VariableChorusTap_hpp
#define LST_VariableChorusTap_hpp

#include "Source.hpp"
#include <memory>
#include "LookupTableNew.hpp"
#include "VariableLookupOscillator.h"
#include "MultiTapDelay.h"
#include "Constant.h"
#include "Add.h"
#include "VariableDelayTap.h"
#include <cassert>

class VariableChorusTap : public Source {

public:
    VariableChorusTap(Source * baseDelay, Source * depth, Source * modulationRate, LookupTableNew * waveform, MultiTapDelay * multitap);
    
    //Source interface
    void Render( long long time ) override;
    std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    //end Source

    void SetBaseDelay(Source * delay);
    void SetDepth(Source * depth);
    void SetFrequency(Source * frequency);
    void Set(Source * delay,
             Source * depth,
             Source * frequency);

    void SetMaximumDelayInSeconds(double seconds);
    std::string serialized() const;
    
private:

    VariableLookupOscillator modulator;
    MultiTapDelay * multiTapDelay;
    Add modulatedTapLengthInSeconds;
    VariableDelayTap variableDelayTap;

    std::vector<double> outputBuffer;
};

#endif

