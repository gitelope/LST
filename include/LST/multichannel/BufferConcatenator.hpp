// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef BufferConcatenator_hpp
#define BufferConcatenator_hpp

#include <LST/Source.hpp>

namespace lst
{

class BufferConcatenator : public Source
{
public:

    BufferConcatenator (std::vector<Source *> && inputs);

    // Source interface
    void Render (long long currentTimeInSamples, int samplesRequested) override;
    void PrepareToPlay (double frameRate, int framesPerBuffer) override;
    Buffer const & out() const override;
    std::vector<Source *> const & children() override;

    void AddInput (Source & newInput);

private:

    std::vector<Source *> inputs;

    // will be a concatenation of input buffers in the order inputs were added
    Buffer output;
};

} // namespace lst

#endif
