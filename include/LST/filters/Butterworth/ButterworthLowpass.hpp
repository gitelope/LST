
#ifndef LST_ButterworthLowpass_hpp
#define LST_ButterworthLowpass_hpp

#include <LST/Source.hpp>
#include <LST/filters/FilterCascade.hpp>

namespace lst
{

/// IIR cascade implementation of continuous-time Butterworth lowpass using the bilinear transform
class ButterworthLowpass : public FilterCascade
{
public:
    ButterworthLowpass (Source & input);
    ButterworthLowpass (Source & input, int order, double cutoffFrequency);

    void SetOrderAndCutoff (int order, double cutoffFrequency);

private:
    void BuildSections () override;

    void CheckOrder() const;
    void CheckCutoffPositive() const;

    int order {0};
    double cutoff {0};
};

} // end namespace lst

#endif
