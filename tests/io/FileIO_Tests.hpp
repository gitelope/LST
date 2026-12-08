// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef FileIO_Tests_hpp
#define FileIO_Tests_hpp

#include <LST/io/file/FileRead.hpp>
#include <LST/io/file/FileWrite.hpp>
#include <cstdint>
#include <filesystem>
#include <vector>

void TestFileIO (TestLog & log)
{
    const std::filesystem::path filepath {std::filesystem::temp_directory_path() / "LST_FileIO_Tests.wav"};
    constexpr std::uint32_t sampleRate {48000};
    constexpr auto interpolation {InterpolationStrategy::linear}; // an arbitrary choice. makes no difference.
    constexpr double threshold {0}; // difference threshold for considering two values equal.

    // test the 3 overloads of FileReader::Read
    // (using 64-bit float PCM since that is what LST uses currently for both processing and transport)
    constexpr FileEncoding encoding {FileEncoding::FloatPCM_64};
    {
        // 1. void Read (LookupTable &)
        {
            // a) mono file
            constexpr std::uint16_t channels {1};
            const Buffer output {-0.3, -0.2, -0.1, 0, 0.1, 0.2, 0.3};
            WriteWAV (output, channels, sampleRate, encoding, filepath);

            LookupTable input {interpolation};
            FileReader reader {filepath};
            reader.Read (input);

            log.Record (areEqual (input.buffer(), output, threshold), "FileIO - write mono file and read in as mono");
        }
        {
            // b) multichannel file (read in interleaved)
            constexpr std::uint16_t channels {3};
            const Buffer output {-0.3, -0.2, -0.1, 0, 0.1, 0.2};
            WriteWAV (output, channels, sampleRate, encoding, filepath);

            LookupTable input {interpolation};
            FileReader reader {filepath};
            reader.Read (input);

            log.Record (areEqual (input.buffer(), output, threshold), "FileIO - write multichannel file and read in interleaved");
        }
    }
    {
        // 2. void Read (LookupTable &, LookupTable &)
        {
            // a) stereo file
            constexpr std::uint16_t channels {2};
            const Buffer output {0.1, 0.2, 0.3, 0.4, 0.5, 0.6};
            WriteWAV (output, channels, sampleRate, encoding, filepath);

            LookupTable L_input {interpolation};
            LookupTable R_input {interpolation};
            FileReader reader {filepath};
            reader.Read (L_input, R_input);
            
            const Buffer L_correct {0.1, 0.3, 0.5};
            const Buffer R_correct {0.2, 0.4, 0.6};
            log.Record (areEqual (L_input.buffer(), L_correct, threshold) &&
                        areEqual (R_input.buffer(), R_correct, threshold),
                        "FileIO - write stereo file and read in as stereo");
        }
        {
            // b) more than two channels: read just the first two
            constexpr std::uint16_t channels {3};
            const Buffer output {0.1, 0.2, 0.3, 0.4, 0.5, 0.6};
            WriteWAV (output, channels, sampleRate, encoding, filepath);

            LookupTable input_0 {interpolation};
            LookupTable input_1 {interpolation};
            FileReader reader {filepath};
            reader.Read (input_0, input_1);

            const Buffer correct_0 {0.1, 0.4};
            const Buffer correct_1 {0.2, 0.5};
            log.Record (areEqual (input_0.buffer(), correct_0, threshold) &&
                        areEqual (input_1.buffer(), correct_1, threshold),
                        "FileIO - write multichannel file and read in the first two channels only");
        }
        {
            // c) mono file: copy to pair of channels
            constexpr std::uint16_t channels {1};
            const Buffer output {0.1, 0.3, 0.5, 0.7, 0.9};
            WriteWAV (output, channels, sampleRate, encoding, filepath);

            LookupTable L_input {interpolation};
            LookupTable R_input {interpolation};
            FileReader reader {filepath};
            reader.Read (L_input, R_input);

            log.Record (areEqual (L_input.buffer(), output, threshold) &&
                        areEqual (R_input.buffer(), output, threshold),
                        "FileIO - write mono file and read into two tables");
        }
    }
    {
        // 3. void Read (std::vector<LookupTable> &)

        constexpr std::uint16_t outputChannels {3};
        const Buffer output {0.1, 0.2, 0.3, 0.4, 0.5, 0.6};
        WriteWAV (output, outputChannels, sampleRate, encoding, filepath);

        const Buffer correct_0 {0.1, 0.4};
        const Buffer correct_1 {0.2, 0.5};
        const Buffer correct_2 {0.3, 0.6};
        {
            // a) empty vector: resize to read all channels
            std::vector<LookupTable> tables;
            FileReader reader {filepath};
            reader.Read (tables);

            log.Record (tables.size() == outputChannels &&
                        areEqual (tables[0].buffer(), correct_0, threshold) &&
                        areEqual (tables[1].buffer(), correct_1, threshold) &&
                        areEqual (tables[2].buffer(), correct_2, threshold),
                        "FileIO - write multichannel file and read all channels into empty vector<LookupTable>");
        }
        {
            // vector populated with LookupTables
            // n = number of LookupTables in vector
            // c = number of channels in file
            {
                // b) n < c
                const int inputChannels {2};
                std::vector<LookupTable> tables (inputChannels, interpolation);
                FileReader reader {filepath};
                reader.Read (tables);

                log.Record (tables.size() == inputChannels &&
                            areEqual (tables[0].buffer(), correct_0, threshold) &&
                            areEqual (tables[1].buffer(), correct_1, threshold),
                            "FileIO - write multichannel file and read first n channels into vector of n tables where n is less than the number of channels");
            }
            {
                // c) n = c
                const int inputChannels {outputChannels};
                std::vector<LookupTable> tables (inputChannels, interpolation);
                FileReader reader {filepath};
                reader.Read (tables);

                log.Record (tables.size() == outputChannels &&
                            areEqual (tables[0].buffer(), correct_0, threshold) &&
                            areEqual (tables[1].buffer(), correct_1, threshold) &&
                            areEqual (tables[2].buffer(), correct_2, threshold),
                            "FileIO - write multichannel file and read all channels into vector passed in with a table for each channel");
            }
            {
                // d) n > c, throw FileReadError
                const int inputChannels {outputChannels + 1}; // passing in more LookupTables than channels for some reason
                std::vector<LookupTable> tables (inputChannels, interpolation);
                FileReader reader {filepath};

                bool testPassed {false};

                try
                {
                    reader.Read (tables);
                }
                catch (FileReadError const & e)
                {
                    testPassed = e.code() == FileReadErrorCode::InvalidArgument;
                }

                log.Record (testPassed, "FileReader - throw FileReadError (InvalidArgument) when Read (vector<LookupTable> &) called with vector containing more tables than channels");
            }
        }
    }

    // make sure exception is thrown if file does not exist
    {
        bool testPassed {false};
        try
        {
            FileReader reader {"this file does not exist"};
        }
        catch (FileReadError const & e)
        {
            testPassed = e.code() == FileReadErrorCode::FileOpenFailure;
        }
        log.Record (testPassed, "FileReader - throw FileReadError (FileOpenFailure) when file does not exist");
    }

    // test encoding/decoding of the 6 sample formats
    {
        constexpr std::uint16_t channels {1};
        const Buffer output {-1, 0, 1};

        {
            // unsigned 8-bit linear PCM
            WriteWAV (output, channels, sampleRate, FileEncoding::LPCM_U8, filepath);

            FileReader reader {filepath};
            LookupTable input {interpolation};
            reader.Read (input);

            const Buffer correctInput {-127/128., 0, 127/128.};
            log.Record (areEqual (input.buffer(), correctInput, 0), "FileIO - test unsigned 8-bit linear PCM reading and writing");
        }
        {
            // signed 16-bit linear PCM
            WriteWAV (output, channels, sampleRate, FileEncoding::LPCM_16, filepath);

            FileReader reader {filepath};
            LookupTable input {interpolation};
            reader.Read (input);

            const Buffer correctInput {-32767/32768., 0, 32767/32768.};
            log.Record (areEqual (input.buffer(), correctInput, 0), "FileIO - test signed 16-bit linear PCM reading and writing");
        }
        {
            // signed 24-bit linear PCM
            WriteWAV (output, channels, sampleRate, FileEncoding::LPCM_24, filepath);

            FileReader reader {filepath};
            LookupTable input {interpolation};
            reader.Read (input);

            const Buffer correctInput {-8388607/8388608., 0, 8388607/8388608.};
            log.Record (areEqual (input.buffer(), correctInput, 0), "FileIO - test signed 24-bit linear PCM reading and writing");
        }
        {
            // signed 32-bit linear PCM
            WriteWAV (output, channels, sampleRate, FileEncoding::LPCM_32, filepath);

            FileReader reader {filepath};
            LookupTable input {interpolation};
            reader.Read (input);

            const Buffer correctInput {-2147483647/2147483648., 0, 2147483647/2147483648.};
            log.Record (areEqual (input.buffer(), correctInput, 0), "FileIO - test signed 32-bit linear PCM reading and writing");
        }
        {
            // 32-bit float PCM
            WriteWAV (output, channels, sampleRate, FileEncoding::FloatPCM_32, filepath);

            FileReader reader {filepath};
            LookupTable input {interpolation};
            reader.Read (input);

            const Buffer correctInput {-1., 0., 1.};
            log.Record (areEqual (input.buffer(), correctInput, 0), "FileIO - test 32-bit float PCM reading and writing");
        }
        {
            // 64-bit float PCM
            WriteWAV (output, channels, sampleRate, FileEncoding::FloatPCM_64, filepath);

            FileReader reader {filepath};
            LookupTable input {interpolation};
            reader.Read (input);

            const Buffer correctInput {-1., 0., 1.};
            log.Record (areEqual (input.buffer(), correctInput, 0), "FileIO - test 64-bit float PCM reading and writing");
        }
    }

    std::filesystem::remove (filepath);
}

#endif
