
#ifndef LST_VariableChorusTap_hpp
#define LST_VariableChorusTap_hpp

#include "Source.hpp"
#include <memory>
#include "LookupTable.hpp"
#include "VariableLookupOscillator.hpp"
#include "MultiTapDelay.hpp"
#include "Constant.hpp"
#include "Add.hpp"
#include "VariableDelayTap.hpp"
#include <cassert>

class VariableChorusTap : public Source {

public:

    VariableChorusTap(Source & baseDelay, Source & depth, Source & modulationRate, LookupTable & waveform, MultiTapDelay & multitap);

    void SetMaximumDelayInSeconds(double seconds);

    //Source interface
    void Render( long long time ) override;
    std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    //end Source

    //std::string serialized() const;
    
private:

    VariableLookupOscillator modulator;
    MultiTapDelay * multiTapDelay;
    Add modulatedTapLengthInSeconds;
    VariableDelayTap variableDelayTap;

    std::vector<double> outputBuffer;
};

#endif

