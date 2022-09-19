
#ifndef LST_ConvolverFFT_hpp
#define LST_ConvolverFFT_hpp

#include "../Source.hpp"
#include <vector>

/// A direct convolver. Applies IR to signal in the time domain. Handles overlap/add internally (output is already overlap/added).

namespace lst
{

class ConvolverFFT : public Source
{
    
public:
    
    ConvolverFFT (std::vector<double> const & impulseResponse,
                  Source & signal);

    //Source
    void Render (long long time, size_t samplesRequested) override;
    std::vector<double> out() const override;
    void PrepareToPlay (double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    
private:
    
    Source * inputSignal; // m
    std::vector<double> output; // m
    std::vector<double> impulseResponse; // n

    // Just long enough to hold the convolution when
    // samplesRequested equals framesPerBuffer.
    std::vector<double> ringBuffer; // m + n - 1
    size_t writeLocation {0};

    // Padded workspaces for the FFT.
    // Probably longer than ring buffer.
    // N >= m = n - 1
    std::vector<double> X; // FFT of input
    std::vector<double> H; // FFT of IR
    
    // bookkeeping for Ooura's FFT
    std::vector<int> ip; // work area for bit reversal
    std::vector<double> w;
    
    void CopyIRtoWorkspaceAndTransform();
    void PrepareVectors (size_t blockSize);
};

} // namespace lst

#endif
