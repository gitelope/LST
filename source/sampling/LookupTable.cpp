
#include <string>
#include <cassert>
#include "LookupTable.hpp"
#include <cmath>

namespace lst
{

LookupTable::LookupTable (InterpolationStrategy is)
{
    SetInterpolationStrategy(is);
}

LookupTable::LookupTable (int size, InterpolationStrategy is)
:table (size,0)
{
    SetInterpolationStrategy(is);
}

LookupTable::LookupTable (Buffer const & samples, InterpolationStrategy is)
:table (samples)
{
    SetInterpolationStrategy(is);
}

LookupTable::LookupTable (Buffer const & table, double sampleRate, InterpolationStrategy is)
:table (table)
{
    sampleRate_ = sampleRate;
    frequency = sampleRate_/size();
    SetInterpolationStrategy(is);
}

LookupTable::LookupTable (Buffer && table, double sampleRate, InterpolationStrategy is)
:table (std::move(table))
{
    sampleRate_ = sampleRate;
    frequency = sampleRate_/size();
    SetInterpolationStrategy (is);
}

void LookupTable::SetInterpolationStrategy(InterpolationStrategy is)
{
    if(is==InterpolationStrategy::linear)
        lookup = &linearInterpolation;
    else if(is==InterpolationStrategy::hermite)
        lookup = &hermiteInterpolation;
    else throw std::invalid_argument("This type of interpolation not supported yet.");
}

double LookupTable::freq() const { return frequency; }
double LookupTable::sampleRate() const{ return sampleRate_; }
// performs linear interpolation
double LookupTable::amplitudeViaPhase (double phase) const
{
    assert (table.size()!=0);
    return lookup (table.size() * phase, table);
}
double LookupTable::amplitudeViaPhaseReversePlayback(double phase) const
{
    // return the sample that ends here, i.e. starts one sample earlier.
    assert(table.size()!=0);
    double sampleIndex = table.size()*phase - 1.;
    if(sampleIndex < 0) sampleIndex += table.size();
    if(sampleIndex >= table.size()) sampleIndex -= table.size();
    assert(sampleIndex>=0 && sampleIndex<table.size());
    return lookup(sampleIndex, table);
}

// performs linear interpolation
double LookupTable::amplitudeViaSample(double sample) const
{
    assert(table.size()!=0);
    return lookup(sample, table);
}

double LookupTable::amplitudeViaWholeNumberSample (int sample) const
{
    assert (table.size()!=0 && sample<table.size());
    return table[sample];
}

int LookupTable::size() const {return table.size();}

void LookupTable::WriteSample (int index, double value)
{
    assert (table.size() != 0);
    assert (index < table.size());
    table[index] = value;
}
void LookupTable::Resize (int tableSize)
{
    table.resize (tableSize,0);
}
void LookupTable::Reset()
{
    for(auto & eachSample : table) eachSample = 0;
}

void GenerateWavetable(WaveShape shape, LookupTable & buffer)
{
    switch (shape)
    {
        case WaveShape::SINE:
            GenerateSineTable (buffer); break;
        case WaveShape::COSINE:
            GenerateCosineTable (buffer); break;
        case WaveShape::INVERTED_SINE:
            GenerateInvertedSineTable (buffer); break;
        case WaveShape::INVERTED_COSINE:
            GenerateInvertedCosineTable (buffer); break;
        case WaveShape::TRIANGLE:
            GenerateTriangleTable (buffer); break;
        case WaveShape::TRIANGLE_ONE_QUARTER:
            GenerateTriangleTable (buffer, 0.25); break;
        case WaveShape::TRIANGLE_HALF:
            GenerateTriangleTable (buffer, 0.5); break;
        case WaveShape::TRIANGLE_THREE_QUARTERS:
            GenerateTriangleTable (buffer, 0.75); break;
        case WaveShape::SQUARE:
            GenerateSquareTable (buffer); break;
        case WaveShape::SAWTOOTH:
            GenerateSawtoothTable (buffer); break;
        case WaveShape::RAMP:
            GenerateRampTable (buffer); break;
        // this exception will be thrown if a new waveshape hasn't yet been added to the above list
        default: throw std::invalid_argument ("waveshape not fully implemented");
    }
}

void GenerateCosineTable (LookupTable & buffer)
{
    const int N = buffer.size();
    for (int n=0; n<N; ++n)
    {
        const double phase = static_cast<double>(n) / N;
        buffer.WriteSample (n, cos(2.*M_PI * phase));
    }
}
void GenerateCosineTable (LookupTable & buffer, double low, double high)
{
    const int N = buffer.size();
    const double A = (high - low) / 2.;
    const double offset = (high + low) / 2.;
    for (int n=0; n<N; ++n)
    {
        const double phase = static_cast<double>(n) / N;
        buffer.WriteSample (n, offset + A * cos(2.*M_PI * phase));
    }
}

void GenerateInvertedCosineTable (LookupTable & buffer)
{
    const int N = buffer.size();
    for (int n=0; n<N; ++n)
    {
        const double phase = static_cast<double>(n) / N;
        buffer.WriteSample (n, -cos(2.*M_PI * phase));
    }
}
void GenerateInvertedCosineTable (LookupTable & buffer, double low, double high)
{
    const int N = buffer.size();
    const double A = (high - low) / 2.;
    const double offset = (high + low) / 2.;
    for (int n=0; n<N; ++n)
    {
        const double phase = static_cast<double>(n) / N;
        buffer.WriteSample (n, offset - A * cos(2.*M_PI * phase));
    }
}

void GenerateSineTable (LookupTable & buffer)
{
    const int N = buffer.size();
    for (int n=0; n<N; ++n)
    {
        const double phase = static_cast<double>(n) / N;
        buffer.WriteSample (n, sin(2.*M_PI * phase));
    }
}
void GenerateSineTable (LookupTable & buffer, double low, double high)
{
    const int N = buffer.size();
    const double A = (high - low) / 2.;
    const double offset = (high + low) / 2.;
    for (int n=0; n<N; ++n)
    {
        const double phase = static_cast<double>(n) / N;
        buffer.WriteSample (n, offset + A * sin(2.*M_PI * phase));
    }
}

void GenerateInvertedSineTable (LookupTable & buffer)
{
    const int N = buffer.size();
    for (int n=0; n<N; ++n)
    {
        const double phase = static_cast<double>(n) / N;
        buffer.WriteSample (n, -sin(2.*M_PI * phase));
    }
}
void GenerateInvertedSineTable (LookupTable & buffer, double low, double high)
{
    const int N = buffer.size();
    const double A = (high - low) / 2.;
    const double offset = (high + low) / 2.;
    for (int n=0; n<N; ++n)
    {
        const double phase = static_cast<double>(n) / N;
        buffer.WriteSample (n, offset - A * sin(2.*M_PI * phase));
    }
}

void GenerateTriangleTable (LookupTable & buffer)
{
    const int N = buffer.size();
    for (int n=0; n<N; ++n)
    {
        const double phase = static_cast<double>(n) / N;
        buffer.WriteSample (n, 2 * abs (2. * (phase + 0.25 - floor (phase + 0.75))) - 1.);
    }
}
void GenerateTriangleTable (LookupTable & buffer, double phaseOffset)
{
    const int N = buffer.size();
    for (int n=0; n<N; ++n)
    {
        const double phase = static_cast<double>(n) / N + phaseOffset;
        buffer.WriteSample (n, 2 * abs (2. * (phase + 0.25 - floor (phase + 0.75))) - 1.);
    }
}
void GenerateTriangleTable (LookupTable & buffer, double phaseOffset, double low, double high)
{
    const int N = buffer.size();
    const double A = (high - low) / 2.;
    const double offset = (high + low) / 2.;
    for (int n=0; n<N; ++n)
    {
        const double phase = static_cast<double>(n) / N + phaseOffset;
        buffer.WriteSample (n, A * (2 * abs (2. * (phase + 0.25 - floor (phase + 0.75))) - 1.) + offset);
    }
}

void GenerateSquareTable (LookupTable & buffer)
{
    const int N = buffer.size();
    for (int n=0; n<N; ++n)
    {
        const double phase = static_cast<double>(n) / N;
        buffer.WriteSample (n, phase < 0.5 ? 1. : -1.);
    }
}

void GenerateSawtoothTable (LookupTable & buffer)
{
    const int N = buffer.size();
    for (int n=0; n<N; ++n)
    {
        const double phase = static_cast<double>(n) / N;
        buffer.WriteSample (n, 2 * (phase - floor (phase + 0.5)));
    }
}

void GenerateRampTable (LookupTable & buffer, double start, double end)
{
    const int N = buffer.size();
    const double delta = (end - start) / N;
    for(int n=0; n<N; ++n)
    {
        buffer.WriteSample (n, start + delta * n);
    }
}

double linearInterpolation (double sample, Buffer const & table)
{
    const int index1 = static_cast<int> (floor (sample));
    const int index2 = static_cast<int> (ceil (sample)) % table.size();

    assert (index1 < table.size());
    assert (index2 < table.size());

    const double a = table [index1];
    const double b = table [index2];
    const double delta_i = sample - index1;
    return a + (b-a) * delta_i;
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

    if (sample < 0 || sample >= table.size()) throw std::invalid_argument("sample index out of range");

    int temp = static_cast<int> (floor (sample - 1.));
    while (temp < 0) temp += table.size();

    // fractional part of sample (0 <= t <= 1):
    const double t = sample - floor (sample);

    const double xneg1  = table[static_cast<int> (temp)];
    const double x0     = table[static_cast<int> (floor (sample))];
    const double x1     = table[static_cast<int> (ceil (sample)) % table.size()];
    const double x2     = table[static_cast<int> (ceil (sample+1)) % table.size()];

    const double a = 1.5 * (x0 - x1) + 0.5 * (x2 - xneg1);
    const double b = xneg1 - 2.5 * x0 + 2 * x1 - 0.5 * x2;
    const double c = 0.5 * (x1 - xneg1);
    const double d = x0;

    const double t_squared = t * t;
    const double t_cubed = t_squared * t;

    return a * t_cubed + b * t_squared + c * t + d;
}

} // namespace lst

