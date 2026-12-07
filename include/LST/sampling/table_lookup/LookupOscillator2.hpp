// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef LST_LookupOscillator2_hpp
#define LST_LookupOscillator2_hpp

#include <LST/Source.hpp>
#include <LST/sampling/LookupTable.hpp>

namespace lst
{

class LookupOscillator2 : public Source
{
public:

    LookupOscillator2 (double gain,
                       Source & frequency,
                       LookupTable & waveTable);

    //Source
    void Render (long long time, int samplesRequested) override;
    Buffer const & out() const override;
    void PrepareToPlay (double sampleRate, int framesPerBuffer) override;
    std::vector<Source *> const & children() override;
    // end Source

private:

    void incrementPhaseASample (double frequency);
    void incrementPhase (double increment);

    double gain;
    double sampleRate {0};
    double phase {0};
    Source & frequency;

    LookupTable & table;
    Buffer buffer;

    std::vector<Source *> children_ {&frequency};
};

} // namespace lst

#endif
