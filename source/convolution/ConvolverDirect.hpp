
#ifndef LST_ConvolverDirect_hpp
#define LST_ConvolverDirect_hpp

#include "../Source.hpp"
#include <vector>

/// A direct convolver. Applies IR to signal in the time domain. Handles overlap/add internally (output is already overlap/added). Good for applying FIRs in situations where direct convolution is faster than FFT multiplication and the four frequency transforms it requires.

namespace lst
{

class ConvolverDirect : public Source
{

public:

    ConvolverDirect (std::vector<double> const & impulseResponse,
                     Source & signal);
    
    // Source interface
    void Render (long long time, size_t samplesRequested) override;
    std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;

private:

    Source * inputSignal;
    std::vector<double> impulseResponse;

    // This ring buffer's length is exactly the length of one convolution.
    // L = x + h - 1
    std::vector<double> ringBuffer;
    size_t writeLocation {0};

    std::vector<double> output;
};

} // namespace lst

#endif
