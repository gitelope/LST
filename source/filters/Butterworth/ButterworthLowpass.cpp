
#include <LST/filters/Butterworth/ButterworthLowpass.hpp>
#include <LST/math/constants.hpp>
#include <cassert>
#include <cmath>
#include <stdexcept>

namespace lst
{

ButterworthLowpass::ButterworthLowpass (Source & input)
:FilterCascade (input)
{}

ButterworthLowpass::ButterworthLowpass (Source & input, int order, double cutoffFrequency)
:FilterCascade (input)
{
    // sampleRate is still 0 here, so this validates and stores without building sections.
    SetOrderAndCutoff (order, cutoffFrequency);
}

void ButterworthLowpass::SetOrderAndCutoff (int order_, double cutoffFrequency_)
{
    // Checked before assigning, so a rejected call leaves the filter unchanged.
    if (order_ < 1) throw std::invalid_argument ("order must be positive");
    if (cutoffFrequency_ <= 0) throw std::invalid_argument ("cutoff must be positive");
    if (sampleRate > 0 && cutoffFrequency_ >= sampleRate / 2.) throw std::invalid_argument ("cutoff must be less than Nyquist");

    order = order_;
    cutoff = cutoffFrequency_;

    if (sampleRate > 0)
    {
        Clear();
        BuildSections();
    }
}

void ButterworthLowpass::BuildSections ()
{
    if (order > 0 && cutoff > 0)
    {
        if (cutoff >= sampleRate/2.) throw std::invalid_argument ("cutoff must be less than Nyquist");

        const double alpha {std::tan (pi * cutoff / sampleRate)};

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
            const double c {-2. * std::cos ((2. * k + order + 1.) / (2. * order) * pi)};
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
}

} // end namespace lst
