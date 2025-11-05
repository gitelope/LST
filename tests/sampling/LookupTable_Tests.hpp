
#ifndef LookupTable_Tests_hpp
#define LookupTable_Tests_hpp

#include <sampling/LookupTable.hpp>
#include <io/FileRead.hpp>
#include "../helper_functions.hpp"
#include <iomanip>
#include <cmath>

void TestLookupTable (TestLog & log, const double threshold)
{
    // load a file from disk and verify its waveform
    {
        // 16-bit Windows linear PCM wav generated in Audacity
        // as sine wave with f = sr/4
        // should be 0 1 0 -1
        // but I get 0 0.999969482421875 3.0517578125e-05 -1
        // the 1 seems to be 1/2^(16-1) too low
        // and the 2nd zero (going down) seems to be 1/2^(16-1) too high
        // not sure why that is. is it a problem with Audacity or
        // libsndfile or how libsndfile is used?
        auto table = readFromDisk ("../sampling/010-1010-1_16-bit.wav", InterpolationStrategy::linear);
        const int bitDepth = 16;

        // 16-bit linear PCM aiff generated in Audacity
        // LookupTable table("../../tests/sampling/010-1010-1_mono_96k_16.aiff");
        // const int bitDepth = 16;

        // 32-bit linear Windows PCM wave generated in Audacity
        //LookupTable table("../../tests/sampling/010-1010-1_mono_96k_32.wav");
        //const int bitDepth = 32;

        const Buffer correctOutput {0,1,0,-1,0,1,0,-1};
        const double custom_threshold = 1./ (pow (2,bitDepth-1));

        Buffer output (table.size());
        for (int i=0; i<output.size(); ++i) output[i] = table.amplitudeViaWholeNumberSample(i);
        log.Record (areEqual(output, correctOutput, custom_threshold), "LookupTable - test file loading");
    }

    // failure to load file results in thrown exception
    {
        bool result = false;
        try
        {
            auto table = readFromDisk ("does not exist.wav", InterpolationStrategy::linear);
        }
        catch (FileReadError const & e)
        {
            result = true;
        }
        log.Record (result,"LookupTable(std::string const &) throws FileReadException if attempt to read file fails.");
    }

    // test LookupTable from Buffer
    const double tableSampleRate = 2;
    {
        const Buffer input {1,2,3,4};
        LookupTable table (input, tableSampleRate, InterpolationStrategy::linear);
        {
            const Buffer phases {0, 0.25, 0.50, 0.75};
            Buffer output (phases.size());
            for (int i=0; i<output.size(); ++i) output[i] = table.amplitudeViaPhase (phases[i]);
            log.Record (areEqual (output, input, threshold), "LookupTable::amplitudeViaPhase() - original signal");
        }
        {
            const Buffer phases {0.125, 0.375, 0.625, 0.875};
            Buffer output (phases.size());
            for (int i=0; i<output.size(); ++i) output[i] = table.amplitudeViaPhase (phases[i]);
            log.Record (areEqual (output, {1.5, 2.5, 3.5, 2.5}, threshold), "LookupTable::amplitudeViaPhase() - fractional indexing");
        }
    }
    {
        const Buffer input = {1,9,3,8,4,7,2,5};
        LookupTable table {input, InterpolationStrategy::linear};
        Buffer output (input.size());
        for (int i=0; i<output.size(); ++i) output[i] = table.amplitudeViaWholeNumberSample (i);
        log.Record(areEqual(output, input, threshold), "LookupTable::amplitudeViaWholeNumberSample() - original signal");
    }

    // test wavetable generation
    {
        // sine
        LookupTable table {8, InterpolationStrategy::linear};
        GenerateWavetable (WaveShape::SINE, table);
        const Buffer correctOutput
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
        Buffer output (table.size());
        for (int i = 0; i<output.size(); i++) output[i] = table.amplitudeViaWholeNumberSample (i);
        log.Record (areEqual (output, correctOutput, threshold), "GenerateWavetable() - sine");
    }
    {
        // cosine
        LookupTable table {8, InterpolationStrategy::linear};
        GenerateWavetable (WaveShape::COSINE, table);
        const Buffer correctOutput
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
        Buffer output (table.size());
        for (int i = 0; i<output.size(); i++) output[i] = table.amplitudeViaWholeNumberSample(i);
        log.Record (areEqual (output, correctOutput, threshold), "GenerateWavetable() - cosine");
    }
    {
        // inverted sine
        LookupTable table {8, InterpolationStrategy::linear};
        GenerateWavetable (WaveShape::INVERTED_SINE, table);
        const Buffer correctOutput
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
        Buffer output (table.size());
        for (int i = 0; i<output.size(); i++) output[i] = table.amplitudeViaWholeNumberSample(i);
        log.Record (areEqual (output, correctOutput, threshold), "GenerateWavetable() - inverted sine");
    }
    {
        // inverted cosine
        LookupTable table {8, InterpolationStrategy::linear};
        GenerateWavetable (WaveShape::INVERTED_COSINE, table);
        const Buffer correctOutput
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
        Buffer output (table.size());
        for (int i = 0; i<output.size(); i++) output[i] = table.amplitudeViaWholeNumberSample(i);
        log.Record (areEqual (output, correctOutput, threshold), "GenerateWavetable() - inverted cosine");
    }
    {
        const auto message = "GenerateSineTable() - non-default values";

        constexpr double low {-5.5};
        constexpr double high {2.3};
        const double mid {(high + low) / 2.};

        LookupTable table {4, InterpolationStrategy::linear};
        GenerateSineTable (table, low, high);
        const Buffer correctOutput
        {
            mid,
            high,
            mid,
            low
        };
        Buffer output (table.size());
        for (int i = 0; i<output.size(); i++) output[i] = table.amplitudeViaWholeNumberSample (i);
        log.Record (areEqual (output, correctOutput, threshold), message);
    }
    {
        const auto message = "GenerateCosineTable() - non-default values";

        constexpr double low {10.};
        constexpr double high {20.};
        const double mid {(high + low) / 2.};

        LookupTable table {4, InterpolationStrategy::linear};
        GenerateCosineTable (table, low, high);
        const Buffer correctOutput
        {
            high,
            mid,
            low,
            mid
        };
        Buffer output (table.size());
        for (int i = 0; i<output.size(); i++) output[i] = table.amplitudeViaWholeNumberSample (i);
        log.Record (areEqual (output, correctOutput, threshold), message);
    }
    {
        const auto message = "GenerateInvertedSineTable() - non-default values";

        constexpr double low {0};
        constexpr double high {1};
        const double mid {(high + low) / 2.};

        LookupTable table {4, InterpolationStrategy::linear};
        GenerateInvertedSineTable (table, low, high);
        const Buffer correctOutput
        {
            mid,
            low,
            mid,
            high
        };
        Buffer output (table.size());
        for (int i = 0; i<output.size(); i++) output[i] = table.amplitudeViaWholeNumberSample (i);
        log.Record (areEqual (output, correctOutput, threshold), message);
    }
    {
        const auto message = "GenerateInvertedCosineTable() - non-default values";

        constexpr double low {17};
        constexpr double high {18};
        const double mid {(high + low) / 2.};

        LookupTable table {4, InterpolationStrategy::linear};
        GenerateInvertedCosineTable (table, low, high);
        const Buffer correctOutput
        {
            low,
            mid,
            high,
            mid
        };
        Buffer output (table.size());
        for (int i = 0; i<output.size(); i++) output[i] = table.amplitudeViaWholeNumberSample (i);
        log.Record (areEqual (output, correctOutput, threshold), message);
    }
    {
        // triangle
        LookupTable table {8, InterpolationStrategy::linear};
        GenerateWavetable (WaveShape::TRIANGLE, table);
        const Buffer correctOutput
        {
            0,
            0.5,
            1.,
            0.5,
            0,
            -0.5,
            -1,
            -0.5
        };
        Buffer output (table.size());
        for (int i = 0; i<output.size(); i++) output[i] = table.amplitudeViaWholeNumberSample(i);
        log.Record (areEqual (output, correctOutput, threshold), "GenerateWavetable() - triangle");
    }
    {
        // triangle - 1/4 phase
        LookupTable table {8, InterpolationStrategy::linear};
        GenerateWavetable (WaveShape::TRIANGLE_ONE_QUARTER, table);
        const Buffer correctOutput
        {
            1.,
            0.5,
            0,
            -0.5,
            -1,
            -0.5,
            0,
            0.5
        };
        Buffer output (table.size());
        for (int i = 0; i<output.size(); i++) output[i] = table.amplitudeViaWholeNumberSample(i);
        log.Record (areEqual (output, correctOutput, threshold), "GenerateWavetable() - triangle, 1/4 starting phase");
    }
    {
        // triangle - 1/2 phase
        LookupTable table {8, InterpolationStrategy::linear};
        GenerateWavetable (WaveShape::TRIANGLE_HALF, table);
        const Buffer correctOutput
        {
            0,
            -0.5,
            -1,
            -0.5,
            0,
            0.5,
            1.,
            0.5
        };
        Buffer output (table.size());
        for (int i = 0; i<output.size(); i++) output[i] = table.amplitudeViaWholeNumberSample(i);
        log.Record (areEqual (output, correctOutput, threshold), "GenerateWavetable() - triangle, 1/2 starting phase");
    }
    {
        // triangle - 3/4 phase
        LookupTable table {8, InterpolationStrategy::linear};
        GenerateWavetable (WaveShape::TRIANGLE_THREE_QUARTERS, table);
        const Buffer correctOutput
        {
            -1,
            -0.5,
            0,
            0.5,
            1.,
            0.5,
            0,
            -0.5
        };
        Buffer output (table.size());
        for (int i = 0; i<output.size(); i++) output[i] = table.amplitudeViaWholeNumberSample(i);
        log.Record (areEqual (output, correctOutput, threshold), "GenerateWavetable() - triangle, 3/4 starting phase");
    }
    {
        const auto message = "GenerateTriangleTable () - phase = 0, low = -1, high = 1";
        LookupTable table {8, InterpolationStrategy::linear};
        constexpr double phase {0};
        constexpr double low {-1};
        constexpr double high {1};
        GenerateTriangleTable (table, phase, low, high);
        const Buffer correctOutput
        {
            0,
            0.5,
            1.,
            0.5,
            0,
            -0.5,
            -1,
            -0.5
        };
        Buffer output (table.size());
        for (int i = 0; i<output.size(); i++) output[i] = table.amplitudeViaWholeNumberSample(i);
        log.Record (areEqual (output, correctOutput, threshold), message);
    }
    {
        const auto message = "GenerateTriangleTable () - phase = 0, low = 0, high = 5";
        LookupTable table {8, InterpolationStrategy::linear};
        constexpr double phase {0};
        constexpr double low {0};
        constexpr double high {5};
        GenerateTriangleTable (table, phase, low, high);
        const Buffer correctOutput
        {
            2.5,
            3.75,
            5,
            3.75,
            2.5,
            1.25,
            0,
            1.25
        };
        Buffer output (table.size());
        for (int i = 0; i<output.size(); i++) output[i] = table.amplitudeViaWholeNumberSample(i);
        log.Record (areEqual (output, correctOutput, threshold), message);
    }
    {
        const auto message = "GenerateTriangleTable () - phase = 0, low = -2, high = 6";
        LookupTable table {8, InterpolationStrategy::linear};
        constexpr double phase {0};
        constexpr double low {-2};
        constexpr double high {6};
        GenerateTriangleTable (table, phase, low, high);
        const Buffer correctOutput
        {
            2,
            4,
            6,
            4,
            2,
            0,
            -2,
            0
        };
        Buffer output (table.size());
        for (int i = 0; i<output.size(); i++) output[i] = table.amplitudeViaWholeNumberSample(i);
        log.Record (areEqual (output, correctOutput, threshold), message);
    }
    {
        const auto message = "GenerateTriangleTable () - phase = -0.25, low = 0, high = 4";
        LookupTable table {8, InterpolationStrategy::linear};
        constexpr double phase {-0.25};
        constexpr double low {0};
        constexpr double high {4};
        GenerateTriangleTable (table, phase, low, high);
        const Buffer correctOutput
        {
            0,
            1,
            2,
            3,
            4,
            3,
            2,
            1
        };
        Buffer output (table.size());
        for (int i = 0; i<output.size(); i++) output[i] = table.amplitudeViaWholeNumberSample(i);
        log.Record (areEqual (output, correctOutput, threshold), message);
    }
    {
        // square
        LookupTable table {8, InterpolationStrategy::linear};
        GenerateWavetable (WaveShape::SQUARE, table);
        const Buffer correctOutput
        {
            1,
            1,
            1,
            1,
            -1,
            -1,
            -1,
            -1
        };
        Buffer output (table.size());
        for (int i = 0; i<output.size(); i++) output[i] = table.amplitudeViaWholeNumberSample(i);
        log.Record (areEqual (output, correctOutput, threshold), "GenerateWavetable() - square");
    }
    {
        // sawtooth
        LookupTable table {8, InterpolationStrategy::linear};
        GenerateWavetable (WaveShape::SAWTOOTH, table);
        const Buffer correctOutput
        {
            0,
            0.25,
            0.5,
            0.75,
            -1,
            -0.75,
            -0.5,
            -0.25
        };
        Buffer output (table.size());
        for (int i = 0; i<output.size(); i++) output[i] = table.amplitudeViaWholeNumberSample(i);
        log.Record (areEqual (output, correctOutput, threshold), "GenerateWavetable() - sawtooth");
    }
    {
        // ramp
        LookupTable table {4, InterpolationStrategy::linear};
        GenerateWavetable (WaveShape::RAMP, table);
        const Buffer correctOutput
        {
            0,
            0.25,
            0.5,
            0.75
        };
        Buffer output (table.size());
        for (int i = 0; i<output.size(); i++) output[i] = table.amplitudeViaWholeNumberSample(i);
        log.Record (areEqual (output, correctOutput, threshold), "GenerateWavetable() - ramp, default");
    }
    {
        // ramp
        LookupTable table {10, InterpolationStrategy::linear};
        const double start = 0;
        const double end = 10;
        GenerateRampTable (table, start, end); // won't quite make it to end. that would be the next sample.

        const Buffer correctOutput {0,1,2,3,4,5,6,7,8,9};

        Buffer output (table.size());
        for (int i = 0; i<output.size(); i++) output[i] = table.amplitudeViaWholeNumberSample(i);
        log.Record (areEqual (output, correctOutput, threshold), "GenerateWavetable() - ramp, custom");
    }

    // test Reset()
    {
        LookupTable table {{0,1,2,4}, InterpolationStrategy::linear};
        table.Reset();
        Buffer output (table.size());
        for (int i = 0; i<output.size(); i++) output[i] = table.amplitudeViaWholeNumberSample(i);
        log.Record (areEqual (output, {0,0,0,0}, threshold), "Reset()");
    }
}

#endif
