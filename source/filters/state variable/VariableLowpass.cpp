
#include "VariableLowpass.hpp"
#include <cmath>
#include <numbers>

namespace lst
{

VariableLowpass::VariableLowpass (Source & input, Source & cutoff, Source & Q)
:input (input)
,cutoff (cutoff)
,Q (Q)
{}

void VariableLowpass::Render (long long /*time*/, int samplesRequested)
{
    const double pi_over_fs = std::numbers::pi / fs;

    auto const & x = input.out();
    auto const & fc = cutoff.out();
    auto const & Q_out = Q.out();

    for (int n = 0; n < samplesRequested; ++n)
    {
        const double alpha = tan (fc[n] * pi_over_fs);
        const double q = 1. / Q_out[n];

        const double d = 1. / (1. + alpha * (alpha + q));
        const double e = alpha * d;
        const double f = alpha * e;

        const double C = x[n] - B;
        output[n] = B + e*A + f*C;
        A = 2. * (d*A + e*C) - A;
        B = 2. * output[n] - B;
    }
}

Buffer const & VariableLowpass::out() const
{
    return output;
}

void VariableLowpass::PrepareToPlay (double sampleRate_, int framesPerBuffer)
{
    output.resize (framesPerBuffer);
    fs = sampleRate_;
    A = 0;
    B = 0;
}

std::vector<Source *> VariableLowpass::children()
{
    return children_;
}

} // end namespace lst
