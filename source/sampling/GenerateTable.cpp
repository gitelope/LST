// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include <LST/math/constants.hpp>
#include <LST/sampling/GenerateTable.hpp>
#include <LST/sampling/LookupTable.hpp>
#include <cmath>
#include <stdexcept>
#include <string>

namespace lst
{

void GenerateWavetable (WaveShape shape, LookupTable & table)
{
    switch (shape)
    {
        case WaveShape::SINE:
            GenerateSineTable (table); return;
        case WaveShape::COSINE:
            GenerateCosineTable (table); return;
        case WaveShape::INVERTED_SINE:
            GenerateInvertedSineTable (table); return;
        case WaveShape::INVERTED_COSINE:
            GenerateInvertedCosineTable (table); return;
        case WaveShape::TRIANGLE:
            GenerateTriangleTable (table); return;
        case WaveShape::TRIANGLE_ONE_QUARTER:
            GenerateTriangleTable (table, 0.25); return;
        case WaveShape::TRIANGLE_HALF:
            GenerateTriangleTable (table, 0.5); return;
        case WaveShape::TRIANGLE_THREE_QUARTERS:
            GenerateTriangleTable (table, 0.75); return;
        case WaveShape::SQUARE:
            GenerateSquareTable (table); return;
        case WaveShape::SAWTOOTH:
            GenerateSawtoothTable (table); return;
        case WaveShape::RAMP:
            GenerateRampTable (table); return;

        // No default case means that when a shape is added to WaveShape but
        // not to this switch, it will be caught by -Wswitch.
    }
    // shape is either:
    // - a defined member of the enum not covered by the above switch
    // - not a defined member of the enum (perhaps arriving from a cast)
    throw std::invalid_argument ("lst::GenerateWavetable: no case for WaveShape value "
                                 + std::to_string (static_cast<int> (shape)) + ".");
}

void GenerateCosineTable (LookupTable & table)
{
    const auto N {table.size()};
    for (int n=0; n<N; ++n)
    {
        const double phase = static_cast<double>(n) / N;
        table[n] = std::cos (2. * pi * phase);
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
        table[n] = offset + A * std::cos (2. * pi * phase);
    }
}

void GenerateInvertedCosineTable (LookupTable & table)
{
    const auto N {table.size()};
    for (int n=0; n<N; ++n)
    {
        const double phase = static_cast<double>(n) / N;
        table[n] = - std::cos (2. * pi * phase);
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
        table[n] = offset - A * std::cos (2. * pi * phase);
    }
}

void GenerateSineTable (LookupTable & table)
{
    const auto N {table.size()};
    for (int n=0; n<N; ++n)
    {
        const double phase = static_cast<double>(n) / N;
        table[n] = std::sin (2. * pi * phase);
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
        table[n] = offset + A * std::sin (2. * pi * phase);
    }
}

void GenerateInvertedSineTable (LookupTable & table)
{
    const auto N {table.size()};
    for (int n=0; n<N; ++n)
    {
        const double phase = static_cast<double>(n) / N;
        table[n] = -std::sin (2. * pi * phase);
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
        table[n] = offset - A * std::sin (2. * pi * phase);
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
