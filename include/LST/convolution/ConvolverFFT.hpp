// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef LST_ConvolverFFT_hpp
#define LST_ConvolverFFT_hpp

#include <LST/Source.hpp>
#include <vector>

/// A direct convolver. Applies IR to signal in the time domain. Handles overlap/add internally (output is already overlap/added).

namespace lst
{

class ConvolverFFT : public Source
{

public:

    ConvolverFFT (Buffer const & impulseResponse,
                  Source & signal);

    //Source
    void Render (long long time, int samplesRequested) override;
    Buffer const & out() const override;
    void PrepareToPlay (double sampleRate, int framesPerBuffer) override;
    std::vector<Source *> const & children() override;

private:

    Source & inputSignal; // m
    Buffer output; // m
    Buffer impulseResponse; // n

    // Just long enough to hold the convolution when
    // samplesRequested equals framesPerBuffer.
    Buffer ringBuffer; // m + n - 1
    int writeLocation {0};

    // Padded workspaces for the FFT.
    // Probably longer than ring buffer.
    // N >= m + n - 1
    Buffer X; // FFT of input
    Buffer H; // FFT of IR

    // Ooura's cos/sin tables, built by rdft() when ip[0] is 0 or N is larger
    // than the tables were built for. Tables for a larger N also serve smaller
    // ones, so w never shrinks.
    Buffer w;

    // ip[0] and ip[1] are the sizes of the tables in w. The rest of ip is
    // bit-reversal indices, built along with w. Never shrinks either.
    std::vector<int> ip;

    void CopyIRtoWorkspaceAndTransform();
    void PrepareBuffers (int blockSize);

    std::vector<Source *> children_ {&inputSignal};
};

} // namespace lst

#endif
