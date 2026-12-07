// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef LST_VariableChorusTap_hpp
#define LST_VariableChorusTap_hpp

#include <LST/delay/RingBuffer.hpp>
#include <LST/delay/VariableDelayTap.hpp>
#include <LST/math/Add.hpp>
#include <LST/sampling/LookupTable.hpp>
#include <LST/sampling/table_lookup/VariableLookupOscillator.hpp>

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

