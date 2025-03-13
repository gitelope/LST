
#ifndef LST_ButterworthHighpass_hpp
#define LST_ButterworthHighpass_hpp

#include "../FilterCascade.hpp"
#include "../../Source.hpp"

namespace lst
{

/// IIR cascade implementation of continuous-time Butterworth highpass using the bilinear transform
class ButterworthHighpass : public FilterCascade
{
public:
    ButterworthHighpass (Source & input, int order, double cutoffFrequency);
private:
    void BuildSections (double sampleRate) override;

    int order;
    double cutoff;
};

} // end namespace lst

#endif
