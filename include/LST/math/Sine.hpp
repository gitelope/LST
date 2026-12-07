// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef LST_Sine_hpp
#define LST_Sine_hpp

#include <LST/Source.hpp>

namespace lst
{

class Sine : public Source
{
public:

    Sine (Source & input);

    // Source interface
    void Render (long long time, int samplesRequested) override;
    Buffer const & out() const override;
    void PrepareToPlay (double sampleRate, int framesPerBuffer) override;
    std::vector<Source *> const & children() override;
    // end Source

private:

    Source & input;
    Buffer buffer;
    std::vector<Source *> children_ {&input};
};

} // namespace lst

#endif

