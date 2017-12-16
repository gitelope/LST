
#ifndef LST_ConvolverFFT_hpp
#define LST_ConvolverFFT_hpp

#include "ConvolverSingleSource.hpp"
#include <vector>

/// A direct convolver. Applies IR to signal in the time domain. Handles overlap/add internally (output is already overlap/added).

namespace lst
{

class ConvolverFFT : public ConvolverSingleSource
{
    
public:
    
    ConvolverFFT(std::vector<double> const & impulseResponse,
                 Source & signal);

    //Source
    void Render(long long time) override;
    std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;

    //Convolver
    void AddNewImpulseResponse(std::vector<double> const & IR) override;
    // AddNewSource sets input to new source for this subclass of Convolver
    void AddNewSource(Source & source) override;
    
    //ConvolverSingleSource
    bool hasSameSource(Source const & source) const override;
    
private:
    
    Source * inputSignal; // m
    std::vector<double> impulseResponse; // n
    
    // output buffer is same size as input buffer
    // extra contains everything that doesn't fit
    // in output region. will be made use of next
    // buffer.
    std::vector<double> output; // m
    std::vector<double> extra; // n-1
    std::vector<double> X; // FFT of input
    std::vector<double> H; // FFT of IR
    
    // bookkeeping for Ooura's FFT
    std::vector<int> ip; // work area for bit reversal
    std::vector<double> w;

    size_t framesPerBuffer;
    
    void CopyIRtoWorkspaceAndTransform();
    void ResizeVectors();
};

} // namespace lst

#endif
