// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef LST_QuadChorus_hpp
#define LST_QuadChorus_hpp

#include <LST/delay/Chorus.hpp>
#include <list>

namespace lst
{

class QuadChorus : public Source
{
public:

    QuadChorus (Source & input, double masterGain, double baseDelay, double depth, double frequency, double wetDryMix, int wavetableSize, InterpolationStrategy);

    // Source interface
    void Render (long long time, int samplesRequested) override;
    Buffer const & out() const override;
    void PrepareToPlay (double sampleRate, int framesPerBuffer) override;
    std::vector<Source *> const & children() override;
    // end Source

private:

    Chorus chorus;
    std::list<LookupTable> waveforms; // to avoid potential invalidation of iterators when adding new members

    std::vector<Source *> children_ {&chorus};
};

} // namespace lst

#endif
