
#ifndef LookupTable_Tests_hpp
#define LookupTable_Tests_hpp

#include "LookupTableNew.hpp"

void TestLookupTableNew()
{
    // test SampleTable from vector
    const double tableSampleRate = 2;
    LookupTableNew sampleTable({1.,2.,3.,4.}, tableSampleRate);
    
    assert(areEqual(sampleTable.amplitudeViaPhase(0), 1., THRESHOLD));
    assert(areEqual(sampleTable.amplitudeViaPhase(0.25), 2., THRESHOLD));
    assert(areEqual(sampleTable.amplitudeViaPhase(0.50), 3., THRESHOLD));
    assert(areEqual(sampleTable.amplitudeViaPhase(0.75), 4., THRESHOLD));
    
    assert(areEqual(sampleTable.amplitudeViaPhase(0.125), 1.5, THRESHOLD));
    assert(areEqual(sampleTable.amplitudeViaPhase(0.375), 2.5, THRESHOLD));
    assert(areEqual(sampleTable.amplitudeViaPhase(0.625), 3.5, THRESHOLD));
    assert(areEqual(sampleTable.amplitudeViaPhase(0.875), 2.5, THRESHOLD));
    
    assert(areEqual(sampleTable.amplitudeViaWholeNumberSample(0), 1., THRESHOLD));
    assert(areEqual(sampleTable.amplitudeViaWholeNumberSample(1), 2., THRESHOLD));
    assert(areEqual(sampleTable.amplitudeViaWholeNumberSample(2), 3., THRESHOLD));
    assert(areEqual(sampleTable.amplitudeViaWholeNumberSample(3), 4., THRESHOLD));
    
    
    // future work: test loading from disk with std::string
    

    // replace with several vectors of random doubles of random length
    {
        const std::vector<double> input = {1,9,3,8,4,7,2,5};
        LookupTableNew table(input);
        
        for(size_t i = 0; i<input.size(); i++)
        {
            assert(areEqual(table.amplitudeViaWholeNumberSample(i), input.at(i), THRESHOLD));
        }
    }
    
    // test wavetable generation
    {
        // sine
        LookupTableNew table(8);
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
        LookupTableNew table(8);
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
        LookupTableNew table(8);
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
        LookupTableNew table(8);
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
