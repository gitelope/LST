
#include "BiquadCascade.hpp"
#include <cassert>

namespace lst
{

BiquadCascade::BiquadCascade (Source & input)
:input(input)
{}

void BiquadCascade::AddBiquad (double b0, double b1, double b2, double a1, double a2)
{
    biquads.emplace_back (b0, b1, b2, a1, a2);
}

void BiquadCascade::Reset ()
{
    for (auto & b : biquads) b.Reset();
}

void BiquadCascade::Render (long long /*time*/, int samplesRequested)
{
    Buffer const & input_ = input.out();
    assert (input_.size() > 0);

    for (int i = 0; i < samplesRequested; ++i)
    {
        double x = input_[i];
        for (auto & biquad : biquads)
        {
            x = biquad.out (x);
        }
        output[i] = x;
    }
}

Buffer const & BiquadCascade::out() const
{
    return output;
}

void BiquadCascade::PrepareToPlay (double /*sampleRate*/, int framesPerBuffer)
{
    Reset(); // zero out filter memory
    output.resize (framesPerBuffer);
}

std::vector<Source *> BiquadCascade::children()
{
    return children_;
}

BiquadCascade::Biquad::Biquad (double b0, double b1, double b2, double a1, double a2)
:b0(b0), b1(b1), b2(b2)
,neg_a1(-a1), neg_a2(-a2)
,d1(0), d2(0)
{}

void BiquadCascade::Biquad::Reset ()
{
    d1 = 0;
    d2 = 0;
}

double BiquadCascade::Biquad::out (double x)
{
    /*

     Direct Form II transposed:

                  b0
     x[n] ------> x ---> + --------------> y[n]
            |            ^            |
            |            |            |
            |         |z^-1|          |
            |            ^            |
            |     b1     |     -a1    |
            |---> x ---> + <--- x <---|
            |            ^            |
            |            |            |
            |         |z^-1|          |
            |            ^            |
            |     b2     |     -a2    |
             ---> x ---> + <--- x <---
     */
    const double y = b0 * x + d1;
    d1 = b1 * x + d2 + neg_a1 * y;
    d2 = b2 * x + neg_a2 * y;

    return y;
}

} // namespace lst

