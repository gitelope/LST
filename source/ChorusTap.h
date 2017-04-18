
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

using SharedChorusTap = std::shared_ptr<class ChorusTap>;

class ChorusTap : public Source {
public:
    ChorusTap(double baseDelay, double chorusDepth, double modulationFrequency,
              SharedLookupTable & waveform, SharedMultiTapDelay & multitap);
    
    //Source interface
    void Render(long long time) override;
    std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    //std::vector<Source &> children() override;
    //end Source
    
    void Set(double delay, double depth, double frequency);
    void SetDelay(double delay);
    void SetDepth(double depth);
    void SetFrequency(double frequency);
    
    double delay();
    double depth();
    double frequency();
    
    std::string serialized();

private:

    double sampleRate;

    SharedMultiTapDelay multiTapDelay;
    SharedLookupOscillator modulator;
    SharedConstant baseTapLengthInSeconds;
    SharedAdd modulatedTapLengthInSeconds;

    SharedVariableDelayTap variableDelayTap;

    std::vector<double> outputBuffer;
};

#endif
