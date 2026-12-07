// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef LST_TabPlay_hpp
#define LST_TabPlay_hpp

#include <LST/Source.hpp>
#include <LST/sampling/LookupTable.hpp>
#include <vector>

namespace lst
{

class TabPlay: public Source
{
public:

    TabPlay (LookupTable const & table, bool repeat);

    // Source interface
    void Render (long long time, int samplesRequested) override;
    Buffer const & out() const override;
    void PrepareToPlay (double sampleRate, int framesPerBuffer) override;
    std::vector<Source *> const & children() override;
    // Source

private:

    LookupTable const & wavetable;
    int sampleIndex {0};
    Buffer buffer;
    bool repeat;
    std::vector<Source *> children_ {};
};

} // namespace lst

#endif
