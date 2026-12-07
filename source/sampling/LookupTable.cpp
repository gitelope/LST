// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include <LST/sampling/LookupTable.hpp>
#include <cassert>
#include <cmath>
#include <stdexcept>
#include <string>

namespace lst
{

LookupTable::LookupTable (InterpolationStrategy strategy)
{
    SetInterpolationStrategy (strategy);
}

LookupTable::LookupTable (int size, InterpolationStrategy strategy)
:table (size,0)
{
    SetInterpolationStrategy (strategy);
}

LookupTable::LookupTable (Buffer const & samples, InterpolationStrategy strategy)
:table (samples)
{
    SetInterpolationStrategy (strategy);
}

LookupTable::LookupTable (Buffer const & table_, double sampleRate, InterpolationStrategy strategy)
:table (table_)
{
    sampleRate_ = sampleRate;
    frequency = sampleRate_ / size();
    SetInterpolationStrategy (strategy);
}

LookupTable::LookupTable (Buffer && table_, double sampleRate, InterpolationStrategy strategy)
:table (std::move (table_))
{
    sampleRate_ = sampleRate;
    frequency = sampleRate_ / size();
    SetInterpolationStrategy (strategy);
}

void LookupTable::SetInterpolationStrategy (InterpolationStrategy strategy)
{
    switch (strategy)
    {
        case InterpolationStrategy::linear:  lookup = &linearInterpolation;  return;
        case InterpolationStrategy::hermite: lookup = &hermiteInterpolation; return;

        // No default case means that when a strategy is added to
        // InterpolationStrategy but not to this switch,
        // it will be caught by -Wswitch.
    }
    // strategy is either:
    // - a defined member of the enum not covered by the above switch
    // - not a defined member of the enum (perhaps arriving from a cast)
    throw std::invalid_argument ("lst::LookupTable::SetInterpolationStrategy: no case for InterpolationStrategy value " + std::to_string (static_cast<int> (strategy)) + ".");
}

double LookupTable::freq() const { return frequency; }
double LookupTable::sampleRate() const { return sampleRate_; }

double LookupTable::amplitudeViaSample (double sample) const
{
    assert (table.size() != 0);
    return lookup (sample, table);
}
double LookupTable::amplitudeViaPhase (double phase) const
{
    assert (table.size() != 0);
    return lookup (table.size() * phase, table);
}
double LookupTable::amplitudeViaPhaseReversePlayback (double phase) const
{
    // return the sample that ends here, i.e. starts one sample earlier.
    assert (table.size() != 0);
    double sampleIndex = table.size() * phase - 1.;
    if (sampleIndex < 0) sampleIndex += table.size();
    if (sampleIndex >= table.size()) sampleIndex -= table.size();
    assert (sampleIndex >= 0 && sampleIndex < table.size());
    return lookup (sampleIndex, table);
}

double const & LookupTable::operator[] (int n) const
{
    assert (n >= 0 && n < table.size());
    return table[n];
}

double & LookupTable::operator[] (int n)
{
    assert (n >= 0 && n < table.size());
    return table[n];
}

Buffer & LookupTable::buffer ()
{
    return table;
}
Buffer const & LookupTable::buffer () const
{
    return table;
}

int LookupTable::size() const {return table.size();}

void LookupTable::Resize (int tableSize)
{
    table.resize (tableSize,0);
}
void LookupTable::Reset()
{
    for (auto & eachSample : table) eachSample = 0;
}
void LookupTable::SetSampleRate (double sampleRate)
{
    sampleRate_ = sampleRate;
}

double linearInterpolation (double sample, Buffer const & table)
{
    if (! (sample >= 0 && sample < table.size()))
    {
        assert (false && "sample index out of range");
        return 0;
    }

    const int index1 = static_cast<int> (std::floor (sample));
    const int index2 = static_cast<int> (std::ceil (sample)) % table.size();

    const double a = table [index1];
    const double b = table [index2];
    const double delta_i = sample - index1;
    return a + (b - a) * delta_i;
}
double hermiteInterpolation (double sample, Buffer const & table)
{
    /*
     four-sample cubic Hermite interpolation

     Interpolates between two samples, x[0] and x[1], using a cubic polynomial,
     f(t) = at^3 + bt^2 + ct + d,
     which contains the two samples such that:
     f(0) = x[0] and f(1) = x[1].

     Furthermore, the interpolating polynomial's derivative,
     f'(t) = 3at^2 + 2bt + c,
     will be required to contain the derivatives at t = 0 and t = 1.

     Note: t is not measured here in seconds but instead in sample periods.

     Since we don't actually have these derivatives, we approximate them with
     the central differences at t = 0 and t = 1, i.e. the slopes of the lines
     passing through neighboring points, requiring the usage of two
     additional samples, x[-1] and x[2]:

     f'(0) = (x[1] - x[-1]) / (1 - -1)
     f'(1) = (x[2] - x[0]) / (2 - 0)

     The constraints for our interpolating function are thus:

     f(0) = x[0]
     f(1) = x[1]
     f'(0) = (x[1] - x[-1]) / 2
     f'(1) = (x[2] - x[0]) / 2

     We can see from our interpolating polynomial and its derivative that

     f(0)  = d
     f(1)  = a + b + c + d
     f'(0) = c
     f'(1) = 3a + 2b + c

     Expressed as an augmented matrix:

     | 0 0 0 1 |  f(0) |
     | 1 1 1 1 |  f(1) |
     | 0 0 1 0 | f'(0) |
     | 3 2 1 0 | f'(1) |

     This reduces to:

     | 1 0 0 0 | -2f(1) + 2f(0) + f'(1) +  f'(0) |
     | 0 1 0 0 |  3f(1) - 3f(0) - f'(1) - 2f'(0) |
     | 0 0 1 0 |                           f'(0) |
     | 0 0 0 1 |           f(0)                  |

     Making use of our constraints, our coefficients can be expressed in terms of our
     four sample values:

     a = (-1/2) x[-1] + (3/2) x[0] - (3/2) x[1] + (1/2) x[2]
     = (3/2) (x[0] - x[1]) + (1/2) (x[2] - x[-1])
     b = x[-1] - (5/2) x[0] + 2 x[1] - (1/2) x[2]
     c = (1/2) (x[1] - x[-1])
     d = x[0]

     */

    if (! (sample >= 0 && sample < table.size()))
    {
        assert (false && "sample index out of range");
        return 0;
    }

    int temp = static_cast<int> (std::floor (sample - 1.));
    while (temp < 0) temp += table.size();

    // fractional part of sample (0 <= t <= 1):
    const double t = sample - std::floor (sample);

    const double xneg1  = table[static_cast<int> (temp)];
    const double x0     = table[static_cast<int> (std::floor (sample))];
    const double x1     = table[static_cast<int> (std::ceil (sample)) % table.size()];
    const double x2     = table[static_cast<int> (std::ceil (sample+1)) % table.size()];

    const double a = 1.5 * (x0 - x1) + 0.5 * (x2 - xneg1);
    const double b = xneg1 - 2.5 * x0 + 2 * x1 - 0.5 * x2;
    const double c = 0.5 * (x1 - xneg1);
    const double d = x0;

    const double t_squared = t * t;
    const double t_cubed = t_squared * t;

    return a * t_cubed + b * t_squared + c * t + d;
}

} // namespace lst

