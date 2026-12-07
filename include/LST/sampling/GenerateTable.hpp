// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef LST_GenerateTable_hpp
#define LST_GenerateTable_hpp

namespace lst
{

class LookupTable;

enum class WaveShape
{
    SINE, COSINE, INVERTED_SINE, INVERTED_COSINE,
    TRIANGLE, TRIANGLE_ONE_QUARTER, TRIANGLE_HALF, TRIANGLE_THREE_QUARTERS,
    SAWTOOTH,
    SQUARE,
    RAMP
};

void GenerateSineTable (LookupTable &);
void GenerateSineTable (LookupTable &, double low, double high);
void GenerateCosineTable (LookupTable &);
void GenerateCosineTable (LookupTable &, double low, double high);
void GenerateInvertedSineTable (LookupTable &);
void GenerateInvertedSineTable (LookupTable &, double low, double high);
void GenerateInvertedCosineTable (LookupTable &);
void GenerateInvertedCosineTable (LookupTable &, double low, double high);

// not band-limited
void GenerateTriangleTable (LookupTable &);
void GenerateTriangleTable (LookupTable &, double phase);
void GenerateTriangleTable (LookupTable &, double phase, double low, double high);

//not band-limited
void GenerateSquareTable (LookupTable &);

//not band-limited
void GenerateSawtoothTable (LookupTable &);

// won't quite make it to the end. end would be the next sample after the ramp
void GenerateRampTable (LookupTable &, double start=0, double end=1);

void GenerateWavetable (WaveShape shape, LookupTable &);

} // namespace lst

#endif
