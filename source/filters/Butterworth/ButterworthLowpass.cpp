
#include "ButterworthLowpass.hpp"
#include <numbers>
#include <cmath>
#include <cassert>

namespace lst
{

ButterworthLowpass::ButterworthLowpass (Source & input, int order, double cutoffFrequency)
:FilterCascade (input)
,order (order)
,cutoff (cutoffFrequency)
{}

void ButterworthLowpass::BuildSections (double sampleRate)
{
    const double alpha {tan (std::numbers::pi * cutoff / sampleRate)};

    // create a first-order section for odd orders
    if (order % 2 == 1)
    {
        const double beta {alpha + 1.};
        const double b0 {alpha/beta};

        FilterCascade::AddFirstOrderFilter (b0,                   // b0
                                            b0,                   // b1
                                            (alpha - 1.) / beta); // a1
    }

    // create second-order sections
    for (int k = 0; k < order/2; ++k)
    {
        const double c {-2. * cos ((2. * k + order + 1.) / (2. * order) * std::numbers::pi)};
        const double alphaSquared {alpha * alpha};
        const double alpha_c {alpha * c};
        const double beta {1. + alpha_c + alphaSquared};
        const double b0 {alphaSquared / beta};

        FilterCascade::AddBiquad (b0,                                    // b0
                                  2. * b0,                               // b1
                                  b0,                                    // b2
                                  2. * (alphaSquared - 1.) / beta,       // a1
                                  (1. - alpha_c + alphaSquared) / beta); // a2
    }
}

} // end namespace lst
