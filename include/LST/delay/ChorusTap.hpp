// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef LST_ChorusTap_hpp
#define LST_ChorusTap_hpp

#include <LST/sampling/LookupTable.hpp>
#include <LST/sampling/table_lookup/LookupOscillator.hpp>
#include <LST/delay/RingBuffer.hpp>
#include <LST/math/AddConstant.hpp>
#include <LST/delay/VariableDelayTap.hpp>

#include <string>

/// A variable delay tap to pull audio from a RingBuffer. Takes a waveform which is scaled by a depth value and offset by a constant base delay to create a time-varying delay. Useful for vibrato and chorus.

namespace lst
{

class ChorusTap : public Source
{
public:
    ChorusTap (double baseDelay, double chorusDepth, double modulationFrequency, LookupTable & waveform, RingBuffer & ringBuffer);

    // Source interface
    void Render (long long time, int samplesRequested) override;
    Buffer const & out() const override;
    void PrepareToPlay (double sampleRate, int framesPerBuffer) override;
    std::vector<Source *> const & children() override;
    // end Source

    std::string serialized() const;

private:

    double baseDelay;

    RingBuffer & ringBuffer;
    LookupOscillator modulator;
    AddConstant modulatedTapLengthInSeconds;
    VariableDelayTap variableDelayTap;

    std::vector<Source *> children_ {&variableDelayTap};
};

} // namespace lst

#endif
