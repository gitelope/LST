
#ifndef ConvolverDirect_hpp
#define ConvolverDirect_hpp

#include "ConvolverSingleSource.hpp"
#include "Source.h"

/// A direct convolver. Applies IR to signal in the time domain. Handles overlap/add internally (output is already overlap/added).

class ConvolverDirect : public ConvolverSingleSource{

public:

    ConvolverDirect(std::vector<double> const & impulseResponse,
              SharedSource & signal);
    
    //Source
    std::vector<double> out(long long time) override;
    void ResetVisitedStatus() override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;

    //Convolver
    void AddNewImpulseResponse(std::vector<double> const & IR) override;
    // AddNewSource sets input to new source for this subclass of Convolver
    void AddNewSource(SharedSource const & source) override;
    
    //ConvolverSingleSource
    bool hasSameSource(SharedSource const & source) const override;

private:

    SharedSource inputSignal;
    std::vector<double> impulseResponse;

    // output buffer is same size as input buffer
    // extra contains everything that doesn't fit
    // in output region. will be made use of next
    // buffer.
    std::vector<double> output, extra;

    long long currentTimeinSamples;
    bool prepared;
    double sampleRate;
};

#endif
