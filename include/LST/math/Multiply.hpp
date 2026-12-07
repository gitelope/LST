// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef LST_Multiply_hpp
#define LST_Multiply_hpp

#include <LST/Source.hpp>

namespace lst
{

class Multiply : public Source
{
public:

    Multiply (Source & A, Source & B);

    // Source interface
    void Render (long long time, int samplesRequested) override;
    Buffer const & out() const override;
    void PrepareToPlay (double sampleRate, int framesPerBuffer) override;
    std::vector<Source *> const & children() override;
    // end Source

private:

    Source & sourceA;
    Source & sourceB;
    std::vector<Source *> children_ {&sourceA, &sourceB};
    Buffer output;
};

} // namespace lst

#endif
