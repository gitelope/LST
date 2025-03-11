
#ifndef LST_ButterworthLowpass_hpp
#define LST_ButterworthLowpass_hpp

#include "../FilterCascade.hpp"
#include "../../Source.hpp"

namespace lst
{

// derives from a subclass of Source
class ButterworthLowpass : public FilterCascade
{
public:
    ButterworthLowpass (Source & input, int order, double cutoffFrequency);
    void PrepareToPlay (double sampleRate, int framesPerBuffer) override;
private:
    int order;
    double cutoff;
    double sampleRate;
};

} // end namespace lst

#endif
