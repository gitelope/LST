// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include <LST/filters/Butterworth/ButterworthBandstop.hpp>
#include <LST/math/constants.hpp>
#include <algorithm>
#include <array>
#include <cassert>
#include <complex>
#include <cmath>
#include <stdexcept>

namespace lst
{

ButterworthBandstop::ButterworthBandstop (Source & input_)
:FilterCascade (input_)
{}

ButterworthBandstop::ButterworthBandstop (Source & input_,
                                          int prototypeOrder_, // order = 2 * prototypeOrder
                                          double lowCutoff_,
                                          double highCutoff_)
:FilterCascade (input_)
{
    // sampleRate is still 0 here, so this validates and stores without building sections.
    SetOrderAndCutoffs (prototypeOrder_, lowCutoff_, highCutoff_);
}

void ButterworthBandstop::SetOrderAndCutoffs (int prototypeOrder_, double lowCutoff_, double highCutoff_)
{
    // Checked before assigning, so a rejected call leaves the filter unchanged.
    if (prototypeOrder_ < 1) throw std::invalid_argument ("order must be positive");
    if (lowCutoff_ <= 0 || highCutoff_ <= 0) throw std::invalid_argument ("cutoffs must be positive");
    if (lowCutoff_ >= highCutoff_) throw std::invalid_argument ("low cutoff must be less than high cutoff");

    prototypeOrder = prototypeOrder_;
    lowCutoff = lowCutoff_;
    highCutoff = highCutoff_;

    if (sampleRate > 0)
    {
        Clear();
        BuildSections();
    }
}

void ButterworthBandstop::BuildSections()
{
    if (prototypeOrder > 0 && lowCutoff > 0 && highCutoff > 0)
    {
        // If the band reaches Nyquist, its top is clamped to 0.99 of Nyquist and
        // its bottom is lowered if needed to stay below the top. The members keep
        // the requested values, which take effect at any sufficiently high
        // sample rate.
        const double effectiveHighCutoff {std::min (highCutoff, 0.99 * sampleRate / 2.)};
        const double effectiveLowCutoff {lowCutoff < effectiveHighCutoff ? lowCutoff : 0.99 * effectiveHighCutoff};

        const double alpha_low  {std::tan (pi * effectiveLowCutoff / sampleRate)};
        const double alpha_high {std::tan (pi * effectiveHighCutoff / sampleRate)};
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

} // end namespace lst
