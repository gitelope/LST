// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef LST_ConvolverDirect_hpp
#define LST_ConvolverDirect_hpp

#include <LST/Source.hpp>
#include <vector>

/// A direct convolver. Applies IR to signal in the time domain. Handles overlap/add internally (output is already overlap/added). Good for applying FIRs in situations where direct convolution is faster than FFT multiplication and the four frequency transforms it requires.

namespace lst
{

class ConvolverDirect : public Source
{

public:

    ConvolverDirect (Buffer const & impulseResponse,
                     Source & signal);

    // Source interface
    void Render (long long time, int samplesRequested) override;
    Buffer const & out() const override;
    void PrepareToPlay (double sampleRate, int framesPerBuffer) override;
    std::vector<Source *> const & children() override;

private:

    Source & inputSignal;
    Buffer impulseResponse;

    // This ring buffer's length is exactly the length of one convolution.
    // L = x + h - 1
    Buffer ringBuffer;
    int writeLocation {0};

    Buffer output;

    std::vector<Source *> children_ {&inputSignal};
};

} // namespace lst

#endif
