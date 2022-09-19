
#ifndef LST_ChorusTap_hpp
#define LST_ChorusTap_hpp

#include "../sampling/LookupTable.hpp"
#include "../sampling/table lookup/LookupOscillator.hpp"
#include "MultiTapDelay.hpp"
#include "../math/Constant.hpp"
#include "../math/Add.hpp"
#include "VariableDelayTap.hpp"

/// A variable delay tap to pull audio from a MultiTapDelay. Takes a waveform which is scaled by a depth value and offset by a constant base delay to create a time-varying delay. Useful for vibrato and chorus.

namespace lst
{

class ChorusTap : public Source
{
public:
    ChorusTap(double baseDelay, double chorusDepth, double modulationFrequency, LookupTable & waveform, MultiTapDelay & multitap);

    // Source interface
    void Render (long long time, size_t samplesRequested) override;
    std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    // end Source

    std::string serialized() const;

private:

    MultiTapDelay & multiTapDelay;
    LookupOscillator modulator;
    Constant baseTapLengthInSeconds;
    Add modulatedTapLengthInSeconds;
    VariableDelayTap variableDelayTap;
    std::vector<Source *> children_ {&variableDelayTap};

    std::vector<double> outputBuffer;
};

} // namespace lst

#endif
