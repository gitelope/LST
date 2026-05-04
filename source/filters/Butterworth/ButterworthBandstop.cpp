
#include <LST/filters/Butterworth/ButterworthBandstop.hpp>
#include <cassert>
#include <complex>
#include <cmath>
#include <numbers>

namespace lst
{

ButterworthBandstop::ButterworthBandstop (Source & input)
:FilterCascade (input)
{}

ButterworthBandstop::ButterworthBandstop (Source & input,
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

void ButterworthBandstop::SetOrderAndCutoffs (int prototypeOrder_, double lowCutoff_, double highCutoff_)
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


void ButterworthBandstop::BuildSections ()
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
            const double b0 {(gamma + 1.) / beta};
            const double b1 {(2. * gamma - 2.) / beta};

            FilterCascade::AddBiquad (b0,                           // b0
                                      b1,                           // b1
                                      b0,                           // b2
                                      b1,                           // a1
                                      (1. + gamma - delta) / beta); // a2
        }

        // create two second-order sections for each prototype SOS
        for (int k = 0; k < prototypeOrder/2; ++k)
        {
            // P = e^(j*theta) where theta is the angle of the first pole in the conjugate pair from the prototype
            const double theta {pi * (2 * k + prototypeOrder + 1) / (2 * prototypeOrder)};
            const std::complex<double> P {std::cos (theta), std::sin (theta)}; // P = e^(j*theta)
            const std::complex<double> A {2. * P};
            const std::complex<double> B {std::sqrt (delta * delta - A * A * gamma)};

            const std::array<std::complex<double>, 2> q_array
            {
                (delta + B) / A, // q1 for first section
                (delta - B) / A  // q2 for second section
            };

            // create two sections of bandpass for each SOS of prototype
            for (auto const & q : q_array)
            {
                const double C = -2. * q.real();
                const double D = std::norm(q);
                const double beta {1. + C + D};

                const double b0 {(gamma + 1.) / beta};

                FilterCascade::AddBiquad (b0,                                    // b0
                                          (2. * gamma - 2.) / beta,              // b1
                                          b0,                                    // b2
                                          (2. * D - 2.) / beta,                  // a1
                                          (1. - C + D) / beta);                  // a2
            }
        }
    }
}

void ButterworthBandstop::CheckOrder() const
{
    if (prototypeOrder < 1) throw std::invalid_argument ("order must be positive");
}

void ButterworthBandstop::CheckCutoffsPositive() const
{
    if (lowCutoff <= 0 || highCutoff <= 0) throw std::invalid_argument ("cutoffs must be positive");
}

void ButterworthBandstop::CheckLowCutoffLessThanHighCutoff() const
{
    if (lowCutoff >= highCutoff) throw std::invalid_argument ("low cutoff must be less than high cutoff");
}

} // end namespace lst
