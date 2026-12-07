// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef LST_VariableLookupOscillator_hpp
#define LST_VariableLookupOscillator_hpp

#include <LST/Source.hpp>
#include <LST/sampling/LookupTable.hpp>

namespace lst
{

class VariableLookupOscillator : public Source
{
public:

    VariableLookupOscillator (Source & gain, Source & freq, LookupTable & table);

    //Source
    void Render (long long time, int samplesRequested) override;
    Buffer const & out() const override;
    void PrepareToPlay (double sampleRate, int framesPerBuffer) override;
    std::vector<Source *> const & children() override;
    // end Source

private:

    void incrementPhaseASample (double frequency);

    double sampleRate {0};
    double phase {0};
    Source & gain;
    Source & frequency;

    LookupTable & table;
    Buffer buffer;

    std::vector<Source *> children_ {&gain, &frequency};
};

} // namespace lst

#endif
