
#include "GenerateTable.hpp"
#include "LookupTable.hpp"
#include <numbers>
#include <cmath>

namespace lst
{

static double constexpr two_pi {2. * std::numbers::pi_v<double>};

void GenerateWavetable (WaveShape shape, LookupTable & buffer)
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
        buffer[n] = cos (two_pi * phase);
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
        buffer[n] = offset + A * cos (two_pi * phase);
    }
}

void GenerateInvertedCosineTable (LookupTable & buffer)
{
    const int N = buffer.size();
    for (int n=0; n<N; ++n)
    {
        const double phase = static_cast<double>(n) / N;
        buffer[n] = -cos (two_pi * phase);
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
        buffer[n] = offset - A * cos (two_pi * phase);
    }
}

void GenerateSineTable (LookupTable & buffer)
{
    const int N = buffer.size();
    for (int n=0; n<N; ++n)
    {
        const double phase = static_cast<double>(n) / N;
        buffer[n] = sin (two_pi * phase);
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
        buffer[n] = offset + A * sin (two_pi * phase);
    }
}

void GenerateInvertedSineTable (LookupTable & buffer)
{
    const int N = buffer.size();
    for (int n=0; n<N; ++n)
    {
        const double phase = static_cast<double>(n) / N;
        buffer[n] = -sin (two_pi * phase);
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
        buffer[n] = offset - A * sin (two_pi * phase);
    }
}

void GenerateTriangleTable (LookupTable & buffer)
{
    const int N = buffer.size();
    for (int n=0; n<N; ++n)
    {
        const double phase = static_cast<double>(n) / N;
        buffer[n] = 2. * abs (2. * (phase + 0.25 - floor (phase + 0.75))) - 1.;
    }
}
void GenerateTriangleTable (LookupTable & buffer, double phaseOffset)
{
    const int N = buffer.size();
    for (int n=0; n<N; ++n)
    {
        const double phase = static_cast<double>(n) / N + phaseOffset;
        buffer[n] = 2. * abs (2. * (phase + 0.25 - floor (phase + 0.75))) - 1.;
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
        buffer[n] = A * (2. * abs (2. * (phase + 0.25 - floor (phase + 0.75))) - 1.) + offset;
    }
}

void GenerateSquareTable (LookupTable & buffer)
{
    const int N = buffer.size();
    for (int n=0; n<N; ++n)
    {
        const double phase = static_cast<double>(n) / N;
        buffer[n] = phase < 0.5 ? 1. : -1.;
    }
}

void GenerateSawtoothTable (LookupTable & buffer)
{
    const int N = buffer.size();
    for (int n=0; n<N; ++n)
    {
        const double phase = static_cast<double>(n) / N;
        buffer[n] = 2. * (phase - floor (phase + 0.5));
    }
}

void GenerateRampTable (LookupTable & buffer, double start, double end)
{
    const int N = buffer.size();
    const double delta = (end - start) / N;
    for(int n=0; n<N; ++n)
    {
        buffer[n] = start + delta * n;
    }
}

} // namespace lst
