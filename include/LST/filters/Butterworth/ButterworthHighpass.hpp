
#ifndef LST_ButterworthHighpass_hpp
#define LST_ButterworthHighpass_hpp

#include <LST/Source.hpp>
#include <LST/filters/FilterCascade.hpp>

namespace lst
{

/// IIR cascade implementation of continuous-time Butterworth highpass using the bilinear transform
class ButterworthHighpass : public FilterCascade
{
public:
    ButterworthHighpass (Source & input);
    ButterworthHighpass (Source & input, int order, double cutoffFrequency);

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
