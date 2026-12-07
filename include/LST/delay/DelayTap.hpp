// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef LST_DelayTap_hpp
#define LST_DelayTap_hpp

#include <LST/delay/RingBuffer.hpp>

/// A fixed delay tap to pull audio from a RingBuffer.

namespace lst
{

class DelayTap : public Source
{
public:

    DelayTap (RingBuffer & ringBuffer, double tapTime);

    double tapTimeInSamples() const;

    //Source
    void Render (long long time, int samplesRequested) override;
    Buffer const & out() const override;
    void PrepareToPlay (double sampleRate, int framesPerBuffer) override;
    std::vector<Source *> const & children() override;
    // end Source

private:

    RingBuffer & ringBuffer;
    Buffer buffer;
    double tapTime;
    double tapTimeInSamples_ {0};
    std::vector<Source *> children_ {&ringBuffer};
};

} // namespace lst

#endif
