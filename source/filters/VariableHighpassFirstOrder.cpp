// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include <LST/filters/VariableHighpassFirstOrder.hpp>
#include <LST/math/constants.hpp>
#include <cmath>

namespace lst
{

VariableHighpassFirstOrder::VariableHighpassFirstOrder (Source & input_, Source & cutoff_)
:input (input_)
,cutoff (cutoff_)
{}

void VariableHighpassFirstOrder::Render (long long /*time*/, int samplesRequested)
{
    auto const & in = input.out();
    auto const & variableCutoff = cutoff.out();
    for (int n=0; n < samplesRequested; ++n)
    {
        const double x = in[n];
        const double fc = variableCutoff[n];
        const double alpha = std::tan (pi * fc / fs);
        const double beta = 1. + alpha;
        const double b0 = 1. / beta;
        const double a1 = (alpha - 1.) / (beta);

        /*

         Direct Form II transposed:

                      b0
         x[n] ------> x ---> + --------------> y[n]
                |            ^            |
                |            |            |
                |         |z^-1|          |
                |            ^            |
                |     b1     |     -a1    |
                 ---> x ---> + <--- x <---
         */

        const double y = b0 * x + d;
        d = -(b0 * x + a1 * y); // b1 = -b0

        output[n] = y;
    }
}

Buffer const & VariableHighpassFirstOrder::out() const
{
    return output;
}

void VariableHighpassFirstOrder::PrepareToPlay (double sampleRate_, int framesPerBuffer)
{
    output.resize (framesPerBuffer);
    fs = sampleRate_;
    d = 0;
}

std::vector<Source *> const & VariableHighpassFirstOrder::children()
{
    return children_;
}

} // end namespace lst
