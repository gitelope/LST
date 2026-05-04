
#include <LST/sampling/GenerateTable.hpp>
#include <LST/sampling/LookupTable.hpp>
#include <numbers>
#include <cmath>

namespace lst
{

static double constexpr two_pi {2. * std::numbers::pi};

void GenerateWavetable (WaveShape shape, LookupTable & table)
{
    switch (shape)
    {
        case WaveShape::SINE:
            GenerateSineTable (table); break;
        case WaveShape::COSINE:
            GenerateCosineTable (table); break;
        case WaveShape::INVERTED_SINE:
            GenerateInvertedSineTable (table); break;
        case WaveShape::INVERTED_COSINE:
            GenerateInvertedCosineTable (table); break;
        case WaveShape::TRIANGLE:
            GenerateTriangleTable (table); break;
        case WaveShape::TRIANGLE_ONE_QUARTER:
            GenerateTriangleTable (table, 0.25); break;
        case WaveShape::TRIANGLE_HALF:
            GenerateTriangleTable (table, 0.5); break;
        case WaveShape::TRIANGLE_THREE_QUARTERS:
            GenerateTriangleTable (table, 0.75); break;
        case WaveShape::SQUARE:
            GenerateSquareTable (table); break;
        case WaveShape::SAWTOOTH:
            GenerateSawtoothTable (table); break;
        case WaveShape::RAMP:
            GenerateRampTable (table); break;
            // this exception will be thrown if a new waveshape hasn't yet been added to the above list
        default: throw std::invalid_argument ("waveshape not fully implemented");
    }
}

void GenerateCosineTable (LookupTable & table)
{
    const auto N {table.size()};
    for (int n=0; n<N; ++n)
    {
        const double phase = static_cast<double>(n) / N;
        table[n] = std::cos (two_pi * phase);
    }
}
void GenerateCosineTable (LookupTable & table, double low, double high)
{
    const auto N {table.size()};
    const double A = (high - low) / 2.;
    const double offset = (high + low) / 2.;
    for (int n=0; n<N; ++n)
    {
        const double phase = static_cast<double>(n) / N;
        table[n] = offset + A * std::cos (two_pi * phase);
    }
}

void GenerateInvertedCosineTable (LookupTable & table)
{
    const auto N {table.size()};
    for (int n=0; n<N; ++n)
    {
        const double phase = static_cast<double>(n) / N;
        table[n] = - std::cos (two_pi * phase);
    }
}
void GenerateInvertedCosineTable (LookupTable & table, double low, double high)
{
    const auto N {table.size()};
    const double A = (high - low) / 2.;
    const double offset = (high + low) / 2.;
    for (int n=0; n<N; ++n)
    {
        const double phase = static_cast<double>(n) / N;
        table[n] = offset - A * std::cos (two_pi * phase);
    }
}

void GenerateSineTable (LookupTable & table)
{
    const auto N {table.size()};
    for (int n=0; n<N; ++n)
    {
        const double phase = static_cast<double>(n) / N;
        table[n] = std::sin (two_pi * phase);
    }
}
void GenerateSineTable (LookupTable & table, double low, double high)
{
    const auto N {table.size()};
    const double A = (high - low) / 2.;
    const double offset = (high + low) / 2.;
    for (int n=0; n<N; ++n)
    {
        const double phase = static_cast<double>(n) / N;
        table[n] = offset + A * std::sin (two_pi * phase);
    }
}

void GenerateInvertedSineTable (LookupTable & table)
{
    const auto N {table.size()};
    for (int n=0; n<N; ++n)
    {
        const double phase = static_cast<double>(n) / N;
        table[n] = -std::sin (two_pi * phase);
    }
}
void GenerateInvertedSineTable (LookupTable & table, double low, double high)
{
    const auto N {table.size()};
    const double A = (high - low) / 2.;
    const double offset = (high + low) / 2.;
    for (int n=0; n<N; ++n)
    {
        const double phase = static_cast<double>(n) / N;
        table[n] = offset - A * std::sin (two_pi * phase);
    }
}

void GenerateTriangleTable (LookupTable & table)
{
    const auto N {table.size()};
    for (int n=0; n<N; ++n)
    {
        const double phase = static_cast<double>(n) / N;
        table[n] = 2. * std::abs (2. * (phase + 0.25 - std::floor (phase + 0.75))) - 1.;
    }
}
void GenerateTriangleTable (LookupTable & table, double phaseOffset)
{
    const auto N {table.size()};
    for (int n=0; n<N; ++n)
    {
        const double phase = static_cast<double>(n) / N + phaseOffset;
        table[n] = 2. * std::abs (2. * (phase + 0.25 - std::floor (phase + 0.75))) - 1.;
    }
}
void GenerateTriangleTable (LookupTable & table, double phaseOffset, double low, double high)
{
    const auto N {table.size()};
    const double A = (high - low) / 2.;
    const double offset = (high + low) / 2.;
    for (int n=0; n<N; ++n)
    {
        const double phase = static_cast<double>(n) / N + phaseOffset;
        table[n] = A * (2. * std::abs (2. * (phase + 0.25 - std::floor (phase + 0.75))) - 1.) + offset;
    }
}

void GenerateSquareTable (LookupTable & table)
{
    const auto N {table.size()};
    for (int n=0; n<N; ++n)
    {
        const double phase = static_cast<double>(n) / N;
        table[n] = phase < 0.5 ? 1. : -1.;
    }
}

void GenerateSawtoothTable (LookupTable & table)
{
    const auto N {table.size()};
    for (int n=0; n<N; ++n)
    {
        const double phase = static_cast<double>(n) / N;
        table[n] = 2. * (phase - std::floor (phase + 0.5));
    }
}

void GenerateRampTable (LookupTable & table, double start, double end)
{
    const auto N {table.size()};
    const double delta = (end - start) / N;
    for(int n=0; n<N; ++n)
    {
        table[n] = start + delta * n;
    }
}

} // namespace lst
