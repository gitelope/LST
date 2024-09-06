
#ifndef LookupTable_Tests_hpp
#define LookupTable_Tests_hpp

#include <sampling/LookupTable.hpp>
#include <io/FileRead.hpp>
#include <iomanip>
#include "../helper_functions.hpp"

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
        auto table = lst::readFromDisk ("sampling/010-1010-1_16-bit.wav", lst::InterpolationStrategy::linear);
        const unsigned int bitDepth = 16;

        // 16-bit linear PCM aiff generated in Audacity
        // lst::LookupTable table("../../tests/sampling/010-1010-1_mono_96k_16.aiff");
        // const unsigned int bitDepth = 16;

        // 32-bit linear Windows PCM wave generated in Audacity
        //lst::LookupTable table("../../tests/sampling/010-1010-1_mono_96k_32.wav");
        //const unsigned int bitDepth = 32;

        const lst::Buffer correctOutput {0,1,0,-1,0,1,0,-1};
        const double custom_threshold = 1./ (pow (2,bitDepth-1));

        lst::Buffer output (table.size());
        for (int i=0; i<output.size(); ++i) output[i] = table.amplitudeViaWholeNumberSample(i);
        log.Record (areEqual(output, correctOutput, custom_threshold), "LookupTable - test file loading");
    }

    // failure to load file results in thrown exception
    {
        bool result = false;
        try
        {
            auto table = lst::readFromDisk ("does not exist.wav", lst::InterpolationStrategy::linear);
        }
        catch (lst::FileReadError const & e)
        {
            result = true;
        }
        log.Record (result,"LookupTable(std::string const &) throws FileReadException if attempt to read file fails.");
    }

    // test LookupTable from Buffer
    const double tableSampleRate = 2;
    {
        const lst::Buffer input {1,2,3,4};
        lst::LookupTable table (input, tableSampleRate, lst::InterpolationStrategy::linear);
        {
            const lst::Buffer phases {0, 0.25, 0.50, 0.75};
            lst::Buffer output (phases.size());
            for (int i=0; i<output.size(); ++i) output[i] = table.amplitudeViaPhase (phases[i]);
            log.Record (areEqual (output, input, threshold), "LookupTable::amplitudeViaPhase() - original signal");
        }
        {
            const lst::Buffer phases {0.125, 0.375, 0.625, 0.875};
            lst::Buffer output (phases.size());
            for (int i=0; i<output.size(); ++i) output[i] = table.amplitudeViaPhase (phases[i]);
            log.Record (areEqual (output, {1.5, 2.5, 3.5, 2.5}, threshold), "LookupTable::amplitudeViaPhase() - fractional indexing");
        }
    }
    {
        const lst::Buffer input = {1,9,3,8,4,7,2,5};
        lst::LookupTable table {input, lst::InterpolationStrategy::linear};
        lst::Buffer output (input.size());
        for (int i=0; i<output.size(); ++i) output[i] = table.amplitudeViaWholeNumberSample (i);
        log.Record(areEqual(output, input, threshold), "LookupTable::amplitudeViaWholeNumberSample() - original signal");
    }

    // test wavetable generation
    {
        // sine
        lst::LookupTable table {8, lst::InterpolationStrategy::linear};
        lst::GenerateWavetable (lst::WaveShape::SINE, table);
        const lst::Buffer correctOutput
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
        lst::Buffer output (table.size());
        for (int i = 0; i<output.size(); i++) output[i] = table.amplitudeViaWholeNumberSample (i);
        log.Record (areEqual (output, correctOutput, threshold), "GenerateWavetable() - sine");
    }
    {
        // cosine
        lst::LookupTable table {8, lst::InterpolationStrategy::linear};
        lst::GenerateWavetable (lst::WaveShape::COSINE, table);
        const lst::Buffer correctOutput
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
        lst::Buffer output (table.size());
        for (int i = 0; i<output.size(); i++) output[i] = table.amplitudeViaWholeNumberSample(i);
        log.Record (areEqual (output, correctOutput, threshold), "GenerateWavetable() - cosine");
    }
    {
        // inverted sine
        lst::LookupTable table {8, lst::InterpolationStrategy::linear};
        lst::GenerateWavetable (lst::WaveShape::INVERTED_SINE, table);
        const lst::Buffer correctOutput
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
        lst::Buffer output (table.size());
        for (int i = 0; i<output.size(); i++) output[i] = table.amplitudeViaWholeNumberSample(i);
        log.Record (areEqual (output, correctOutput, threshold), "GenerateWavetable() - inverted sine");
    }
    {
        // inverted cosine
        lst::LookupTable table {8, lst::InterpolationStrategy::linear};
        lst::GenerateWavetable (lst::WaveShape::INVERTED_COSINE, table);
        const lst::Buffer correctOutput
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
        lst::Buffer output (table.size());
        for (int i = 0; i<output.size(); i++) output[i] = table.amplitudeViaWholeNumberSample(i);
        log.Record (areEqual (output, correctOutput, threshold), "GenerateWavetable() - inverted cosine");
    }

    // test Reset()
    {
        lst::LookupTable table {{0,1,2,4}, lst::InterpolationStrategy::linear};
        table.Reset();
        lst::Buffer output (table.size());
        for (int i = 0; i<output.size(); i++) output[i] = table.amplitudeViaWholeNumberSample(i);
        log.Record (areEqual (output, {0,0,0,0}, threshold), "Reset()");
    }
}

#endif
