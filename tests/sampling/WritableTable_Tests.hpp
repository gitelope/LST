
#ifndef WriteableTable_Tests_hpp
#define WriteableTable_Tests_hpp

#include "WritableTable.h"

void TestWritableTable()
{
    {
        // replace with several vectors of random doubles of random length
        const std::vector<double> input = {1,9,3,8,4,7,2,5};
        WritableTable table(input);
        
        for(size_t i = 0; i<input.size(); i++)
        {
            assert(areEqual(table.amplitudeViaWholeNumberSample(i), input.at(i), THRESHOLD));
        }
    }
    // test wavetable generation
    {
        // sine
        WritableTable table(8);
        GenerateWavetable(WaveShape::SINE, table);

        const auto correctOutput = std::vector<double>
        {
            0,
            sin(M_PI/4.),
            1,
            sin(M_PI/4.),
            0,
            -sin(M_PI/4.),
            -1,
            -sin(M_PI/4.)
        };

        for(size_t i = 0; i<table.size(); i++)
        {
            assert(areEqual(table.amplitudeViaWholeNumberSample(i), correctOutput[i], THRESHOLD));
        }
    }
    {
        // cosine
        WritableTable table(8);
        GenerateWavetable(WaveShape::COSINE, table);
        
        const auto correctOutput = std::vector<double>
        {
            1,
            sin(M_PI/4.),
            0,
            -sin(M_PI/4.),
            -1,
            -sin(M_PI/4.),
            0,
            sin(M_PI/4.)
        };
        
        for(size_t i = 0; i<table.size(); i++)
        {
            assert(areEqual(table.amplitudeViaWholeNumberSample(i), correctOutput[i], THRESHOLD));
        }
    }
    {
        // inverted sine
        WritableTable table(8);
        GenerateWavetable(WaveShape::INVERTED_SINE, table);
        
        const auto correctOutput = std::vector<double>
        {
            0,
            -sin(M_PI/4.),
            -1,
            -sin(M_PI/4.),
            0,
            sin(M_PI/4.),
            1,
            sin(M_PI/4.)
        };
        
        for(size_t i = 0; i<table.size(); i++)
        {
            assert(areEqual(table.amplitudeViaWholeNumberSample(i), correctOutput[i], THRESHOLD));
        }
    }
    {
        // inverted cosine
        WritableTable table(8);
        GenerateWavetable(WaveShape::INVERTED_COSINE, table);
        
        const auto correctOutput = std::vector<double>
        {
            -1,
            -sin(M_PI/4.),
            0,
            sin(M_PI/4.),
            1,
            sin(M_PI/4.),
            0,
            -sin(M_PI/4.)
        };
        
        for(size_t i = 0; i<table.size(); i++)
        {
            assert(areEqual(table.amplitudeViaWholeNumberSample(i), correctOutput[i], THRESHOLD));
        }
    }
}

#endif
