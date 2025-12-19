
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
    // N >= m = n - 1
    Buffer X; // FFT of input
    Buffer H; // FFT of IR

    // bookkeeping for Ooura's FFT
    std::vector<int> ip; // work area for bit reversal
    Buffer w;

    void CopyIRtoWorkspaceAndTransform();
    void PrepareBuffers (int blockSize);

    std::vector<Source *> children_ {&inputSignal};
};

} // namespace lst

#endif
