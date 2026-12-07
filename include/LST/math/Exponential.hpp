// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef LST_Exponential_hpp
#define LST_Exponential_hpp

#include <LST/Source.hpp>

namespace lst
{

class Exponential : public Source
{
public:

    Exponential (double base, Source & exponent);

    // Source interface
    void Render (long long time, int samplesRequested) override;
    Buffer const & out() const override;
    void PrepareToPlay (double sampleRate, int framesPerBuffer) override;
    std::vector<Source *> const & children() override;
    // end Source

private:

    double base;
    Source & exponent;
    std::vector<Source *> children_ {&exponent};
    Buffer output;
};

} // namespace lst

#endif
