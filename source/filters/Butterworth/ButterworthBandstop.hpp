
#ifndef LST_ButterworthBandstop_hpp
#define LST_ButterworthBandstop_hpp

#include "../FilterCascade.hpp"
#include "../../Source.hpp"

namespace lst
{

/// IIR cascade implementation of continuous-time Butterworth bandpass using the bilinear transform
class ButterworthBandstop : public FilterCascade
{
public:
    ButterworthBandstop (Source & input,
                         int prototypeOrder /* order = 2 * prototypeOrder */,
                         double lowCutoff, double highCutoff);
private:
    void BuildSections (double sampleRate) override;

    int prototypeOrder;
    double lowCutoff;
    double highCutoff;
};

} // end namespace lst

#endif
