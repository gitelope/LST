// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef LST_MonoToStereo_hpp
#define LST_MonoToStereo_hpp

#include <LST/Source.hpp>

namespace lst
{

class MonoToStereo : public Source
{
public:

    MonoToStereo (Source & monoSource);

    // Source interface
    void Render (long long time, int samplesRequested) override;
    Buffer const & out() const override; // interleaved stereo output
    void PrepareToPlay (double sampleRate, int framesPerBuffer) override;
    std::vector<Source *> const & children() override;
    // end Source

private:

    Source & source;
    Buffer interleavedStereoBuffer;
    std::vector<Source *> children_ {&source};
};

} // namespace lst

#endif
