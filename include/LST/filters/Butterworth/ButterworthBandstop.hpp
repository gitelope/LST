
#ifndef LST_ButterworthBandstop_hpp
#define LST_ButterworthBandstop_hpp

#include <LST/Source.hpp>
#include <LST/filters/FilterCascade.hpp>

namespace lst
{

/// IIR cascade implementation of continuous-time Butterworth bandstop using the bilinear transform
class ButterworthBandstop : public FilterCascade
{
public:

    ButterworthBandstop (Source & input);

    // Throws std::invalid_argument if any of these are true:
    //     prototypeOrder < 1
    //     either cutoff <= 0
    //     lowCutoff >= highCutoff
    ButterworthBandstop (Source & input,
                         int prototypeOrder, // order = 2 * prototypeOrder
                         double lowCutoff,
                         double highCutoff);

    // Not for use during playback.
    //
    // Throws std::invalid_argument if any of these are true:
    //     prototypeOrder < 1
    //     either cutoff <= 0
    //     lowCutoff >= highCutoff
    //     highCutoff >= Nyquist (if sample rate has been set)
    void SetOrderAndCutoffs (int prototypeOrder, // order = 2 * prototypeOrder
                             double lowCutoff,
                             double highCutoff);

private:

    void BuildSections () override;

    int prototypeOrder {0}; // order = 2 * prototypeOrder
    double lowCutoff {0};
    double highCutoff {0};
};

} // end namespace lst

#endif
