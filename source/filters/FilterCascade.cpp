// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include <LST/filters/FilterCascade.hpp>
#include <cassert>

namespace lst
{

/* FilterCascade */

FilterCascade::FilterCascade (Source & input_)
:input (input_)
{}

std::vector<Buffer> FilterCascade::coefficients () const
{
    std::vector<Buffer> result;

    for (auto const & f : firstOrderFilters)
        result.emplace_back (f.coefficients());

    for (auto const & b : biquads)
        result.emplace_back (b.coefficients());

    return  result;
}

void FilterCascade::AddBiquad (double b0, double b1, double b2, double a1, double a2)
{
    biquads.emplace_back (b0, b1, b2, a1, a2);
}

void FilterCascade::AddFirstOrderFilter (double b0, double b1, double a1)
{
    firstOrderFilters.emplace_back (b0, b1, a1);
}

void FilterCascade::Reset ()
{
    for (auto & f : firstOrderFilters) f.Reset();
    for (auto & b : biquads) b.Reset();
}

void FilterCascade::Clear ()
{
    firstOrderFilters.clear();
    biquads.clear();
}

// Source interface
void FilterCascade::Render (long long /*time*/, int samplesRequested)
{
    Buffer const & input_ = input.out();
    assert (input_.size() > 0);

    for (int i = 0; i < samplesRequested; ++i)
    {
        double x = input_[i];
        for (auto & firstOrder : firstOrderFilters)
        {
            x = firstOrder.out (x);
        }
        for (auto & biquad : biquads)
        {
            x = biquad.out (x);
        }
        output[i] = x;
    }
}

Buffer const & FilterCascade::out () const
{
    return output;
}

void FilterCascade::PrepareToPlay (double sampleRate_, int framesPerBuffer)
{
    assert (sampleRate_ != 0);

    output.resize (framesPerBuffer);

    if (sampleRate_ == sampleRate)
    {
        /* same sample rate: keep cascade. reset filter memory */
        Reset();
    }
    else
    {
        /* new sample rate: (re)build cascade */
        sampleRate = sampleRate_;
        Clear();
        BuildSections ();
    }
}

std::vector<Source *> const & FilterCascade::children()
{
    return children_;
}
// end Source interface


/* FilterCascade::Biquad */

FilterCascade::Biquad::Biquad (double b0_, double b1_, double b2_, double a1, double a2)
:b0(b0_), b1(b1_), b2(b2_)
,neg_a1(-a1), neg_a2(-a2)
,d1(0), d2(0)
{}

void FilterCascade::Biquad::Reset ()
{
    d1 = 0;
    d2 = 0;
}

double FilterCascade::Biquad::out (double x)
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

Buffer FilterCascade::Biquad::coefficients() const
{
    return Buffer {b0, b1, b2, 1., -neg_a1, -neg_a2};
}

/* FilterCascade::FirstOrderFilter */

FilterCascade::FirstOrderFilter::FirstOrderFilter (double b0_, double b1_, double a1)
:b0(b0_), b1(b1_)
,neg_a1(-a1)
,d(0)
{}

void FilterCascade::FirstOrderFilter::Reset ()
{
    d = 0;
}

double FilterCascade::FirstOrderFilter::out (double x)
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
             ---> x ---> + <--- x <---
     */
    const double y = b0 * x + d;
    d = b1 * x + neg_a1 * y;

    return y;
}

Buffer FilterCascade::FirstOrderFilter::coefficients() const
{
    return Buffer {b0, b1, 1., -neg_a1};
}

} // namespace lst

