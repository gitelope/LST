// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef LST_VariableDelayTap_hpp
#define LST_VariableDelayTap_hpp

#include <LST/delay/RingBuffer.hpp>

/// Returns audio from a RingBuffer according to its delay time.

namespace lst
{

class VariableDelayTap : public Source
{
public:

    VariableDelayTap (RingBuffer & ringBuffer, Source & tapTime);

    double tapTimeInSamples() const;

    //Source
    void Render (long long time, int samplesRequested) override;
    Buffer const & out() const override;
    void PrepareToPlay (double sampleRate, int framesPerBuffer) override;
    std::vector<Source *> const & children() override;

private:

    RingBuffer & ringBuffer;
    Buffer buffer;
    Source & tapTime; //input signal used for variable tap length
    std::vector<Source *> children_ {&tapTime, &ringBuffer};
};

} // namespace lst

#endif
