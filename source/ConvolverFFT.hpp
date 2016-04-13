
#ifndef ConvolverFFT_hpp
#define ConvolverFFT_hpp

#include "Convolver.hpp"
#include "Source.h"

/// A direct convolver. Applies IR to signal in the time domain. Handles overlap/add internally (output is already overlap/added).

class ConvolverFFT : public Convolver{
    
public:
    
    ConvolverFFT(std::vector<double> const & impulseResponse,
                 SharedSource & signal);

    //Source
    std::vector<double> const & out(unsigned long long int time) override;
    void ResetVisitedStatus() override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;

    //Convolver
    void AddNewImpulseResponse(std::vector<double> const & IR) override;
    bool hasSameSource(SharedSource const & source) const override;
    
private:
    
    SharedSource inputSignal; // m
    std::vector<double> impulseResponse; // n
    
    // output buffer is same size as input buffer
    // extra contains everything that doesn't fit
    // in output region. will be made use of next
    // buffer.
    std::vector<double> output; // m
    std::vector<double> extra; // n-1
    std::vector<double> X; // m+n-1
    std::vector<double> H; // m+n-1
    
    // bookkeeping for Ooura's FFT
    std::vector<int> ip; // work area for bit reversal
    std::vector<double> w;
    
    bool alreadyVisited, prepared;
    double sampleRate;
    size_t framesPerBuffer;
    
    void CopyIRtoWorkspaceAndTransform();
    void ResizeVectors();
};

#endif
