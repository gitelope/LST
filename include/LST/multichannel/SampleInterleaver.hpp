// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef LST_SampleInterleaver_hpp
#define LST_SampleInterleaver_hpp

#include <LST/Source.hpp>
#include <initializer_list>

/// Takes multiple Sources and interleaves their output.

/// For use with class Audio, which wraps PortAudio. Multichannel audio needs to be interlaced before passing on to the callback.

namespace lst
{

class SampleInterleaver : public Source
{
public:

    // pass in stereo pair by reference
    SampleInterleaver (double gain, Source & L, Source & R);

    // pass in an arbitrary number of Source pointers in an initializer list
    SampleInterleaver (double gain, std::initializer_list<Source *> list);

    int channels() const;

    //Source
    void Render (long long time, int samplesRequested) override;
    Buffer const & out() const override;
    void PrepareToPlay (double sampleRate, int framesPerBuffer) override;
    std::vector<Source *> const & children() override;
    // end Source

private:

    std::vector<Source *> soundSources;
    double gain;
    Buffer buffer;
};

} // namespace lst

#endif
