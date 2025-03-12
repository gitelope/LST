
#ifndef LST_ButterworthLowpass_hpp
#define LST_ButterworthLowpass_hpp

#include "../FilterCascade.hpp"
#include "../../Source.hpp"

namespace lst
{

/// IIR cascade implementation of continuous-time Butterworth lowpass using the bilinear transform
class ButterworthLowpass : public FilterCascade
{
public:
    ButterworthLowpass (Source & input, int order, double cutoffFrequency);
private:
    void BuildSections (double sampleRate) override;

    int order;
    double cutoff;
};

} // end namespace lst

#endif
