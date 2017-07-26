
#ifndef LookupTable_Tests_hpp
#define LookupTable_Tests_hpp

#include "LookupTable.hpp"
#include "TestLog.hpp"

// future work: test loading from disk with std::string

void TestLookupTable(TestLog & log)
{
    // test SampleTable from vector
    const double tableSampleRate = 2;
    {
        const std::vector<double> input
        {1,2,3,4};
        LookupTable table(input, tableSampleRate);
        
        {
            const std::vector<double> phases
            {0, 0.25, 0.50, 0.75};

            std::vector<double> output;
            for(size_t i=0; i<phases.size(); ++i)
            {
                output.emplace_back(table.amplitudeViaPhase(phases[i]));
            }
            
            log.Record(areEqual(output, input, THRESHOLD), "LookupTable::amplitudeViaPhase() - original signal");
        }
        {
            const std::vector<double> phases
            {0.125, 0.375, 0.625, 0.875};
            
            std::vector<double> output;
            for(size_t i=0; i<phases.size(); ++i)
            {
                output.emplace_back(table.amplitudeViaPhase(phases[i]));
            }
            
            const std::vector<double> correctOutput
            {1.5, 2.5, 3.5, 2.5};
            
            log.Record(areEqual(output, correctOutput, THRESHOLD),"LookupTable::amplitudeViaPhase() - fractional indexing");
        }
    }

    // replace with several vectors of random doubles of random length
    {
        const std::vector<double> input = {1,9,3,8,4,7,2,5};
        LookupTable table(input);

        std::vector<double> output;
        for(size_t i=0; i<input.size(); ++i)
        {
            output.emplace_back(table.amplitudeViaWholeNumberSample(i));
        }
    
        log.Record(areEqual(output, input, THRESHOLD), "LookupTable::amplitudeViaWholeNumberSample() - original signal");
    }

    // test wavetable generation
    {
        // sine
        LookupTable table(8);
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

        bool testResult = true;
        for(size_t i = 0; i<table.size(); i++)
        {
            if( !areEqual(table.amplitudeViaWholeNumberSample(i), correctOutput[i], THRESHOLD) )
            {
                testResult = false;
            }
        }
        log.Record(testResult, "GenerateWavetable() - sine");
    }
    {
        // cosine
        LookupTable table(8);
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
        
        bool testResult = true;
        for(size_t i = 0; i<table.size(); i++)
        {
            if( !areEqual(table.amplitudeViaWholeNumberSample(i), correctOutput[i], THRESHOLD) )
            {
                testResult = false;
            }
        }
        log.Record(testResult, "GenerateWavetable() - cosine");
    }
    {
        // inverted sine
        LookupTable table(8);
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
        
        bool testResult = true;
        for(size_t i = 0; i<table.size(); i++)
        {
            if( !areEqual(table.amplitudeViaWholeNumberSample(i), correctOutput[i], THRESHOLD) )
            {
                testResult = false;
            }
        }
        log.Record(testResult, "GenerateWavetable() - inverted sine");
    }
    {
        // inverted cosine
        LookupTable table(8);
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
        
        bool testResult = true;
        for(size_t i = 0; i<table.size(); i++)
        {
            if( !areEqual(table.amplitudeViaWholeNumberSample(i), correctOutput[i], THRESHOLD) )
            {
                testResult = false;
            }
        }
        log.Record(testResult, "GenerateWavetable() - inverted cosine");
    }
}

#endif
