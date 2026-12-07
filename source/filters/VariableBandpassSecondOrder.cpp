// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include <LST/filters/VariableBandpassSecondOrder.hpp>
#include <LST/math/constants.hpp>
#include <cmath>

namespace lst
{

VariableBandpassSecondOrder::VariableBandpassSecondOrder (Source & input_,
                                                          Source & lowCutoff_, Source & highCutoff_)
:input (input_)
,lowCutoff (lowCutoff_)
,highCutoff (highCutoff_)
{}

void VariableBandpassSecondOrder::Render (long long /*time*/, int samplesRequested)
{
    auto const & in = input.out();
    auto const & variableLow = lowCutoff.out();
    auto const & variableHigh = highCutoff.out();
    for (int n=0; n < samplesRequested; ++n)
    {
        const double x = in[n];

        const double f_low = variableLow[n];
        const double f_high = variableHigh[n];

        const double alpha_low = std::tan (pi * f_low / fs);
        const double alpha_high = std::tan (pi * f_high / fs);

        const double delta = alpha_high - alpha_low;
        const double gamma = alpha_high * alpha_low;

        const double beta = 1. + delta + gamma;

        const double b0 = delta / beta;
        // b1 = 0;
        // b2 = -b0;

        const double neg_a1 = 2. * (1. - gamma) / beta;
        const double neg_a2 = (delta - gamma - 1.) / beta;

        /*

         Direct Form II transposed:

                      b0
         x[n] ------> x ---> + --------------> y[n]
                |            ^            |
                |            |            |
                |         |z^-1|          |
                |            ^            |
                |            |     -a1    |
                |            + <--- x <---|
                |            ^            |
                |            |            |
                |         |z^-1|          |
                |            ^            |
                |     b2     |     -a2    |
                 ---> x ---> + <--- x <---
         */

        const double y = b0 * x + d1;
        d1 = d2 + neg_a1 * y;
        d2 = neg_a2 * y - b0 * x; // b2 = -b0

        output[n] = y;
    }
}

Buffer const & VariableBandpassSecondOrder::out() const
{
    return output;
}

void VariableBandpassSecondOrder::PrepareToPlay (double sampleRate_, int framesPerBuffer)
{
    output.resize (framesPerBuffer);
    fs = sampleRate_;

    // reset memory
    d1 = 0;
    d2 = 0;
}

std::vector<Source *> const & VariableBandpassSecondOrder::children()
{
    return children_;
}

} // end namespace lst
