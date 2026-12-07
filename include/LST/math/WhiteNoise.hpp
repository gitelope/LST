// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef LST_WhiteNoise_hpp
#define LST_WhiteNoise_hpp

#include <LST/Source.hpp>
#include <random>

// uses Mersenne Twister introduced with C++11 standard library

namespace lst
{

class WhiteNoise : public Source
{
public:

    WhiteNoise();

    //Source
    void Render (long long time, int samplesRequested) override;
    Buffer const & out() const override;
    void PrepareToPlay (double sampleRate, int framesPerBuffer) override;
    std::vector<Source *> const & children() override;
    // end Source

private:

    std::mt19937_64 mersenneTwister;
    std::uniform_real_distribution<double> uniformDistribution;

    Buffer buffer;

    std::vector<Source *> children_ {};
};

} // namespace lst

#endif
