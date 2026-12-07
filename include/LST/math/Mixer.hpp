// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef LST_Mixer_hpp
#define LST_Mixer_hpp

#include <LST/Source.hpp>

namespace lst
{

class Mixer :  public Source
{

public:

    explicit Mixer (double masterGain);
    void AddSource (Source & source, double gain);

    //Source
    void Render (long long time, int samplesRequested) override;
    Buffer const & out() const override;
    void PrepareToPlay (double sampleRate, int framesPerBuffer) override;
    std::vector<Source *> const & children() override;
    // end Source

private:

    double masterGain;
    std::vector<Source *> soundSources;
    Buffer gains;
    Buffer output;
};

} // namespace lst

#endif
