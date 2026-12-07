// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef LST_Subtract_hpp
#define LST_Subtract_hpp

#include <LST/Source.hpp>

namespace lst
{

class Subtract :  public Source
{

public:

    Subtract (Source & A, Source & B);

    /* Source ABC */
    void Render (long long time, int samplesRequested) override;
    Buffer const & out() const override;
    void PrepareToPlay (double sampleRate, int framesPerBuffer) override;
    std::vector<Source *> const & children() override;
    /* end Source */

private:

    Source & sourceA;
    Source & sourceB;
    Buffer buffer;
    double sampleRate;
    std::vector<Source *> children_ {&sourceA, &sourceB};
};

} // namespace lst

#endif
