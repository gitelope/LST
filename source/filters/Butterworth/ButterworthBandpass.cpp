
#include <LST/filters/Butterworth/ButterworthBandpass.hpp>
#include <cassert>
#include <complex>
#include <cmath>
#include <numbers>

namespace lst
{

ButterworthBandpass::ButterworthBandpass (Source & input)
:FilterCascade (input)
{}

ButterworthBandpass::ButterworthBandpass (Source & input,
                                          int prototypeOrder /* order = 2 * prototypeOrder */,
                                          double lowCutoff, double highCutoff)
:FilterCascade (input)
,prototypeOrder (prototypeOrder)
,lowCutoff (lowCutoff)
,highCutoff (highCutoff)
{
    CheckOrder();
    CheckCutoffsPositive();
    CheckLowCutoffLessThanHighCutoff();
}

void ButterworthBandpass::SetOrderAndCutoffs (int prototypeOrder_, double lowCutoff_, double highCutoff_)
{
    prototypeOrder = prototypeOrder_;
    lowCutoff = lowCutoff_;
    highCutoff = highCutoff_;

    CheckOrder();
    CheckCutoffsPositive();
    CheckLowCutoffLessThanHighCutoff();

    if (sampleRate > 0)
    {
        Clear();
        BuildSections();
    }
}

void ButterworthBandpass::BuildSections ()
{
    if (prototypeOrder > 0 && lowCutoff > 0 && highCutoff > 0)
    {
        constexpr double pi {std::numbers::pi};

        if (highCutoff >= sampleRate/2.) throw std::invalid_argument ("high cutoff must be less than Nyquist");

        const double alpha_low  {std::tan (pi * lowCutoff / sampleRate)};
        const double alpha_high {std::tan (pi * highCutoff / sampleRate)};
        const double delta {alpha_high - alpha_low};
        const double gamma {alpha_high * alpha_low};

        // Add a second-order section for the prototype first-order section with pole e^(j*pi)
        if (prototypeOrder % 2 == 1)
        {
            const double beta {1. + delta + gamma};
            const double b0 {delta / beta};

            FilterCascade::AddBiquad (b0,                           // b0
                                      0,                            // b1
                                      -b0,                          // b2
                                      2. * (gamma - 1.) / beta,     // a1
                                      (1. - delta + gamma) / beta); // a2
        }

        // create two second-order sections for each prototype SOS
        for (int k = 0; k < prototypeOrder/2; ++k)
        {
            // P = e^(j*theta) where theta is the angle of the first pole in the conjugate pair from the prototype
            const double theta {pi * (2 * k + prototypeOrder + 1) / (2 * prototypeOrder)};
            const std::complex<double> P {std::cos (theta), std::sin (theta)}; // P = e^(j*theta)
            const std::complex<double> delta_P {delta * P};
            const std::complex<double> A {std::sqrt (delta_P * delta_P - 4 * gamma)};

            const std::array<std::complex<double>, 2> q_array
            {
                (delta_P + A) / 2., // q1 for first section
                (delta_P - A) / 2.  // q2 for second section
            };

            // create two sections of bandpass for each SOS of prototype
            for (auto const & q : q_array)
            {
                const double C = -2. * q.real();
                const double D = std::norm(q);
                const double beta {1. + C + D};

                const double b0 {delta / beta};

                FilterCascade::AddBiquad (b0,                                    // b0
                                          0,                                     // b1
                                          -b0,                                   // b2
                                          (2. * D - 2.) / beta,                  // a1
                                          (1. - C + D) / beta);                  // a2
            }
        }
    }
}

void ButterworthBandpass::CheckOrder() const
{
    if (prototypeOrder < 1) throw std::invalid_argument ("order must be positive");
}

void ButterworthBandpass::CheckCutoffsPositive() const
{
    if (lowCutoff <= 0 || highCutoff <= 0) throw std::invalid_argument ("cutoffs must be positive");
}

void ButterworthBandpass::CheckLowCutoffLessThanHighCutoff() const
{
    if (lowCutoff >= highCutoff) throw std::invalid_argument ("low cutoff must be less than high cutoff");
}

} // end namespace lst
