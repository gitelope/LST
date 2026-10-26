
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

    // Throws std::invalid_argument if any of these are true:
    //     order < 1
    //     cutoffFrequency <= 0
    ButterworthLowpass (Source & input,
                        int order,
                        double cutoffFrequency);

    // Not for use during playback.
    //
    // Throws std::invalid_argument if any of these are true:
    //     order < 1
    //     cutoffFrequency <= 0
    //     cutoffFrequency >= Nyquist (if sample rate has been set)
    void SetOrderAndCutoff (int order,
                            double cutoffFrequency);

private:

    void BuildSections () override;

    int order {0};
    double cutoff {0};
};

} // end namespace lst

#endif
