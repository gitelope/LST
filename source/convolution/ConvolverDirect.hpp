
#ifndef LST_ConvolverDirect_hpp
#define LST_ConvolverDirect_hpp

#include "ConvolverSingleSource.hpp"
#include <vector>

/// A direct convolver. Applies IR to signal in the time domain. Handles overlap/add internally (output is already overlap/added).

namespace lst
{

class ConvolverDirect : public ConvolverSingleSource
{

public:

    ConvolverDirect(std::vector<double> const & impulseResponse,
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

    Source * inputSignal;
    std::vector<double> impulseResponse;

    // output buffer is same size as input buffer
    // extra contains everything that doesn't fit
    // in output region. will be made use of next
    // buffer.
    std::vector<double> output, extra;
};

} // namespace lst

#endif
