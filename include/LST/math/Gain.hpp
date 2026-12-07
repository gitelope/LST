// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef LST_Gain_hpp
#define LST_Gain_hpp

#include <LST/Source.hpp>

namespace lst
{

class Gain : public Source
{
public:

    Gain (double gain, Source & input);

    // Source interface
    void Render (long long time, int samplesRequested) override;
    Buffer const & out() const override;
    void PrepareToPlay (double sampleRate, int framesPerBuffer) override;
    std::vector<Source *> const & children() override;
    // end Source

private:

    Source & input;
    double gain;
    Buffer buffer;

    std::vector<Source *> children_ {&input};
};

} // namespace lst

#endif
