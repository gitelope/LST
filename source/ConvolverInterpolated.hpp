
#ifndef ConvolverInterpolated_hpp
#define ConvolverInterpolated_hpp

#include "Source.h"
#include "ConvolverSingleSource.hpp"

/// ConvolverInterpolated takes in two IRs. For each input sample,
/// it interpolates linearly in the time domain between the two IRs
/// with weighting based on the sample number divided by the buffer length.

class ConvolverInterpolated : public ConvolverSingleSource
{

public:

    ConvolverInterpolated(std::vector<double> const & impulseResponse,
               std::vector<double> const & impulseResponse2,
              SharedSource & signal);
    

    //Source interface
    std::vector<double> out(unsigned long long int time) override;
    void ResetVisitedStatus() override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;

    //Convolver interface
    void AddNewImpulseResponse(std::vector<double> const & IR) override;
    // AddNewSource sets input to new source for this subclass of Convolver
    void AddNewSource(SharedSource const & source) override;
    
    //ConvolverSingleSource interface
    bool hasSameSource(SharedSource const & source) const override;

private:

    void ComputeInterpolatedImpulse(double ratio);
    void MoveExtraIntoOutput();
    // best to maintain vectors, vector refs, vector *s, or shared_ptr<vector> ?
    std::vector<double> impulseResponse;
    std::vector<double> impulseResponse2;
    std::vector<double> interpolated;

    SharedSource inputSignal;

    // needs output buffer and "overlap" buffer
    // (quotes are used on overlap because the output buffer
    // also overlaps.)
    std::vector<double> output;
    std::vector<double> extra; // hold onto for later overlap

    bool alreadyVisited = false;
    bool prepared = false;
    double sampleRate = 0;
};

#endif
