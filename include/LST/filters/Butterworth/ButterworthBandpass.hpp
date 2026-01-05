
#ifndef LST_ButterworthBandpass_hpp
#define LST_ButterworthBandpass_hpp

#include <LST/Source.hpp>
#include <LST/filters/FilterCascade.hpp>

namespace lst
{

/// IIR cascade implementation of continuous-time Butterworth bandpass using the bilinear transform
class ButterworthBandpass : public FilterCascade
{
public:
    ButterworthBandpass (Source & input);
    ButterworthBandpass (Source & input,
                         int prototypeOrder /* order = 2 * prototypeOrder */,
                         double lowCutoff, double highCutoff);

    void SetOrderAndCutoffs (int prototypeOrder, double lowCutoff, double highCutoff);

private:
    void BuildSections () override;

    void CheckOrder() const;
    void CheckCutoffsPositive() const;
    void CheckLowCutoffLessThanHighCutoff() const;

    int prototypeOrder {0};
    double lowCutoff {0};
    double highCutoff {0};
};

} // end namespace lst

#endif
