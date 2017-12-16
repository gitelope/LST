
#ifndef LST_ConvolverInterpolated_hpp
#define LST_ConvolverInterpolated_hpp

#include "ConvolverSingleSource.hpp"
#include <vector>

/// ConvolverInterpolated takes in two IRs. For each input sample,
/// it interpolates linearly in the time domain between the two IRs
/// with weighting based on the sample number divided by the buffer length.

namespace lst
{

class ConvolverInterpolated : public ConvolverSingleSource
{

public:

    ConvolverInterpolated(std::vector<double> const & impulseResponse,
               std::vector<double> const & impulseResponse2,
              Source & signal);
    

    // Source interface
    void Render(long long time) override;
    std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;

    //Convolver interface
    void AddNewImpulseResponse(std::vector<double> const & IR) override;
    // AddNewSource sets input to new source for this subclass of Convolver
    void AddNewSource(Source & source) override;
    
    //ConvolverSingleSource interface
    bool hasSameSource(Source const & source) const override;

private:

    void ComputeInterpolatedImpulse(double ratio);
    void MoveExtraIntoOutput();
    // best to maintain vectors, vector refs, vector *s, or shared_ptr<vector> ?
    std::vector<double> impulseResponse;
    std::vector<double> impulseResponse2;
    std::vector<double> interpolated;

    Source * inputSignal;

    // needs output buffer and "overlap" buffer
    // (quotes are used on overlap because the output buffer
    // also overlaps.)
    std::vector<double> output;
    std::vector<double> extra; // hold onto for later overlap
};

} // namespace lst

#endif
