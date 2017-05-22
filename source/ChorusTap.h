
#ifndef LST_ChorusTap_h
#define LST_ChorusTap_h

#include "Source.hpp"
#include <memory>
#include "LookupTable.h"
#include "LookupOscillator.h"
#include "MultiTapDelay.h"
#include "Constant.h"
#include "Add.h"
#include "VariableDelayTap.h"
#include <cassert>

class ChorusTap : public Source {
public:
    ChorusTap(double baseDelay, double chorusDepth, double modulationFrequency,
              LookupTable * waveform, MultiTapDelay * multitap);
    
    //Source interface
    void Render(long long time) override;
    std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    //end Source
    
    void Set(double delay, double depth, double frequency);
    void SetDelay(double delay);
    void SetDepth(double depth);
    void SetFrequency(double frequency);
    
    double delay() const;
    double depth() const;
    double frequency() const;
    
    std::string serialized() const;

private:

    double sampleRate;

    MultiTapDelay * multiTapDelay;
    LookupOscillator modulator;
    Constant baseTapLengthInSeconds;
    Add modulatedTapLengthInSeconds;

    VariableDelayTap variableDelayTap;

    std::vector<double> outputBuffer;
};

#endif
