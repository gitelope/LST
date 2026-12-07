// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef LST_ArrayWrapper_hpp
#define LST_ArrayWrapper_hpp

#include <LST/Source.hpp>
#include <cassert>

//this exists for JUCE interoperability
//if not given an input array during the current tick,
//it will zero out the stale buffer before returning.

namespace lst
{

class ArrayWrapper : public Source
{
public:

    //Source
    void Render (long long time, int samplesRequested) override;
    Buffer const & out() const override;
    void PrepareToPlay (double frameRate, int framesPerBuffer) override;
    std::vector<Source *> const & children() override;
    // end Source

    template <typename numericType>
    void LoadArray (numericType const * source, int length)
    {
        assert (length <= outputBuffer.size());
        for (int i = 0; i < length; ++i)
        {
            outputBuffer[i] = source[i];
        }
    }

private:

    Buffer outputBuffer;
    std::vector<Source *> children_ {};
};

} // namespace lst

#endif
