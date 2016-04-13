
#ifndef ConvolverDirect_hpp
#define ConvolverDirect_hpp

#include "Convolver.hpp"
#include "Source.h"

/// A direct convolver. Applies IR to signal in the time domain. Handles overlap/add internally (output is already overlap/added).

class ConvolverDirect : public Convolver{

public:

    ConvolverDirect(std::vector<double> const & impulseResponse,
              SharedSource & signal);
    
    //Source
    std::vector<double> const & out(unsigned long long int time) override;
    void ResetVisitedStatus() override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;

    //Convolver
    void AddNewImpulseResponse(std::vector<double> const & IR) override;
    bool hasSameSource(SharedSource const & source) const override;

private:

    SharedSource inputSignal;
    std::vector<double> impulseResponse;

    // output buffer is same size as input buffer
    // extra contains everything that doesn't fit
    // in output region. will be made use of next
    // buffer.
    std::vector<double> output, extra;

    bool alreadyVisited, prepared;
    double sampleRate;
};

#endif
