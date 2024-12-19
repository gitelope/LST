
#ifndef LST_ChorusTap_hpp
#define LST_ChorusTap_hpp

#include "../sampling/LookupTable.hpp"
#include "../sampling/table_lookup/LookupOscillator.hpp"
#include "RingBuffer.hpp"
#include "../math/Constant.hpp"
#include "../math/Add.hpp"
#include "VariableDelayTap.hpp"

/// A variable delay tap to pull audio from a RingBuffer. Takes a waveform which is scaled by a depth value and offset by a constant base delay to create a time-varying delay. Useful for vibrato and chorus.

namespace lst
{

class ChorusTap : public Source
{
public:
    ChorusTap(double baseDelay, double chorusDepth, double modulationFrequency, LookupTable & waveform, RingBuffer & ringBuffer);

    // Source interface
    void Render (long long time, int samplesRequested) override;
    Buffer const & out() const override;
    void PrepareToPlay (double sampleRate, int framesPerBuffer) override;
    std::vector<Source *> children() override;
    // end Source

    std::string serialized() const;

private:

    RingBuffer & ringBuffer;
    LookupOscillator modulator;
    Constant baseTapLengthInSeconds;
    Add modulatedTapLengthInSeconds;
    VariableDelayTap variableDelayTap;
    std::vector<Source *> children_ {&variableDelayTap};
};

} // namespace lst

#endif
