// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef LST_VariableMixer_hpp
#define LST_VariableMixer_hpp

#include <LST/math/Constant.hpp>

namespace lst
{

class VariableMixer : public Source
{
public:

    VariableMixer (Source & masterGain);
    void AddSource (Source & source, Source & gain);

    //Source
    void Render (long long time, int samplesRequested) override;
    Buffer const & out() const override;
    void PrepareToPlay (double sampleRate, int framesPerBuffer) override;
    std::vector<Source *> const & children() override;
    // end Source

private:

    Source & masterGain;
    std::vector<Source *> soundSources;
    std::vector<Source *> gains;

    Buffer output;

    std::vector<Source *> children_ {&masterGain};
};

} // namespace lst

#endif
