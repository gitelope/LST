// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include <LST/filters/StateVariableFilter.hpp>
#include <LST/math/constants.hpp>
#include <cmath>

namespace lst
{

StateVariableFilter::StateVariableFilter (Type type_, Source & input_, Source & cutoff_, Source & Q_)
:type (type_)
,input (input_)
,cutoff (cutoff_)
,Q (Q_)
{}

void StateVariableFilter::Render (long long /*time*/, int samplesRequested)
{
    const double pi_over_fs = pi / fs;

    auto const & x = input.out();
    auto const & fc = cutoff.out();
    auto const & Q_out = Q.out();

    for (int n = 0; n < samplesRequested; ++n)
    {
        const double alpha = std::tan (fc[n] * pi_over_fs);
        const double q = 1. / Q_out[n];

        const double d = 1. / (1. + alpha * (alpha + q));
        const double e = alpha * d;
        const double f = alpha * e;

        const double C = x[n] - B;
        const double bandpass = d*A + e*C;
        const double lowpass = B + e*A + f*C;
        A = 2 * bandpass - A;
        B = 2 * lowpass - B;

        switch (type)
        {
            case Type::LOWPASS:     output[n] = lowpass;                               break;
            case Type::HIGHPASS:    output[n] = x[n] - q * bandpass - lowpass;         break;
            case Type::BANDPASS:    output[n] = bandpass;                              break;
            case Type::PEAK:        output[n] = 2. * lowpass + q * bandpass - x[n];    break;
            case Type::NOTCH:       output[n] = x[n] - q * bandpass;                   break;
            case Type::ALLPASS:     output[n] = x[n] - 2. * q * bandpass;              break;

            // No default case means that when a type is added to Type but not
            // to this switch, it will be caught by -Wswitch.
        }
    }
}

Buffer const & StateVariableFilter::out() const
{
    return output;
}

void StateVariableFilter::PrepareToPlay (double sampleRate_, int framesPerBuffer)
{
    output.resize (framesPerBuffer);
    fs = sampleRate_;
    A = 0;
    B = 0;
}

std::vector<Source *> const & StateVariableFilter::children()
{
    return children_;
}

} // end namespace lst
