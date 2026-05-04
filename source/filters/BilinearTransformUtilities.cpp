

#include <LST/filters/BilinearTransformUtilities.hpp>
#include <cmath>
#include <numbers>

namespace lst
{

double dt2ct (double f, double sampleRate)
{
    constexpr double pi {std::numbers::pi};
    return sampleRate / pi * std::tan (pi * f / sampleRate);
}

double ct2dt (double F, double sampleRate)
{
    constexpr double pi {std::numbers::pi};
    return sampleRate / pi * std::atan (pi * F / sampleRate);
}

} // end namespace lst
