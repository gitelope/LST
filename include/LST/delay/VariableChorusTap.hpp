
#ifndef LST_VariableChorusTap_hpp
#define LST_VariableChorusTap_hpp

#include "../sampling/LookupTable.hpp"
#include "../sampling/table_lookup/VariableLookupOscillator.hpp"
#include "RingBuffer.hpp"
#include "../math/Add.hpp"
#include "VariableDelayTap.hpp"

namespace lst
{

class VariableChorusTap : public Source
{

public:

    VariableChorusTap (Source & baseDelay, Source & depth, Source & modulationRate, LookupTable & waveform, RingBuffer & ringBuffer);

    void SetMaximumDelayInSeconds (double seconds);

    // Source interface
    void Render (long long time, int samplesRequested) override;
    Buffer const & out() const override;
    void PrepareToPlay (double sampleRate, int framesPerBuffer) override;
    std::vector<Source *> const & children() override;
    // end Source

private:

    VariableLookupOscillator modulator;
    RingBuffer & ringBuffer;
    Add modulatedTapLengthInSeconds;
    VariableDelayTap variableDelayTap;
    std::vector<Source *> children_ {&variableDelayTap};
};

} // namespace lst

#endif

