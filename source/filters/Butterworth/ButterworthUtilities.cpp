
#include "ButterworthUtilities.hpp"
#include "../BilinearTransformUtilities.hpp"
#include <cmath>

namespace lst
{

int butterworthLowpassOrder (double bandedgeFrequency, double bandedgeAttenuation,
                             double stopbandFrequency, double stopbandAttenuation,
                             double sampleRate)
{
    return static_cast<int> (ceil (butterworthLowpassFractionalOrder (bandedgeFrequency, bandedgeAttenuation,
                                                                           stopbandFrequency, stopbandAttenuation,
                                                                           sampleRate)));
}

double butterworthLowpassFractionalOrder (double bandedgeFrequency, double bandedgeAttenuation,
                                          double stopbandFrequency, double stopbandAttenuation,
                                          double sampleRate)
{
    // pre-warp discrete-time frequencies
    const double F_edge {dt2ct (bandedgeFrequency, sampleRate)};
    const double F_stop {dt2ct (stopbandFrequency, sampleRate)};

    return log (sqrt ((pow (10.,-stopbandAttenuation/10) - 1) / (pow (10.,-bandedgeAttenuation/10) - 1))) / log (F_stop / F_edge);
}

double butterworthLowpassCutoff (int order,
                                 double stopbandFrequency, double stopbandAttenuation,
                                 double sampleRate)
{
    // pre-warp discrete-time frequency
    const double F_stop {dt2ct (stopbandFrequency, sampleRate)};

    return ct2dt (F_stop / pow ((pow (10., -stopbandAttenuation/10.) - 1.), 1. / (2.*order)),
                  sampleRate);
}

} // end namespace lst
