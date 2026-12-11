// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef VariableChorus_Tests_hpp
#define VariableChorus_Tests_hpp

#include "../equality_tests.hpp"
#include "../partial_block_and_prepare_checks.hpp"
#include <LST/GraphManager.hpp>
#include <LST/delay/VariableChorus.hpp>
#include <LST/math/Constant.hpp>
#include <LST/sampling/LookupTable.hpp>
#include <LST/sampling/table_lookup/TabPlay.hpp>
#include <algorithm>
#include <limits>
#include <list>
#include <stdexcept>

void TestVariableChorus (TestLog & log, const double threshold)
{
    const double sampleRate = 48000;
    const int wavetableSize = 16384;
    const bool antiAliasing = false;
    {
        // pass-through
        Constant dryGain(1);
        Constant masterGain(1);

        const Buffer input {8,6,7,5,3,0,9};
        const int framesPerBuffer = input.size();

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(table,false); //one shot

        LookupTable sineTable(framesPerBuffer, InterpolationStrategy::linear);
        GenerateWavetable(WaveShape::SINE,sineTable);
        VariableChorus chorus(tabPlay, dryGain, masterGain, wavetableSize, InterpolationStrategy::linear, InterpolationStrategy::linear, antiAliasing);

        GraphManager graphManager(chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        log.Record(areEqual(graphManager.out(), input, threshold), "VariableChorus - original signal");
    }
    {
        // constant single-sample delay
        Constant baseDelay(1./sampleRate);
        Constant dryGain(0);
        Constant wetGain(1);
        Constant masterGain(1);
        Constant depth(0);
        Constant modulationRate(0);

        const double maxBaseDelay = baseDelay.value();
        const double maxDepth = depth.value();
        const double maxRate = modulationRate.value();

        const Buffer input {8,6,7,5,3,0,9};
        const int framesPerBuffer = input.size();
        const Buffer correctOutput {0,8,6,7,5,3,0};

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(table,false); //one shot

        VariableChorus chorus(tabPlay, dryGain, masterGain, wavetableSize, InterpolationStrategy::linear, InterpolationStrategy::linear, antiAliasing);

        LookupTable sineTable(framesPerBuffer, InterpolationStrategy::linear);
        GenerateWavetable(WaveShape::SINE,sineTable);
        chorus.CreateNewTapWithWaveform(wetGain, baseDelay, depth, modulationRate, sineTable, maxBaseDelay, maxDepth, maxRate);

        GraphManager graphManager(chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        log.Record(areEqual(graphManager.out(), correctOutput, threshold), "VariableChorus - constant single-sample delay");
    }
    {
        // constant fractional delay
        Constant baseDelay (0.75/sampleRate);

        Constant zero(0);
        Constant one(1);
        Constant dryGain(0);
        Constant wetGain(1);
        Constant masterGain(1);
        Constant depth(0);
        Constant modulationRate(0);

        const double maxBaseDelay = baseDelay.value();
        const double maxDepth = depth.value();
        const double maxRate = modulationRate.value();

        const Buffer input {8,6,7,5,3,0,9};
        const int framesPerBuffer = input.size();
        const Buffer correctOutput {2.,7.5,6.25,6.5,4.5,2.25,2.25};

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(table,false); //one shot

        VariableChorus chorus(tabPlay, dryGain, masterGain, wavetableSize, InterpolationStrategy::linear, InterpolationStrategy::linear, antiAliasing);

        LookupTable sineTable(framesPerBuffer, InterpolationStrategy::linear);
        GenerateWavetable(WaveShape::SINE,sineTable);
        chorus.CreateNewTapWithWaveform(wetGain, baseDelay, depth, modulationRate, sineTable, maxBaseDelay, maxDepth, maxRate);

        GraphManager graphManager(chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        log.Record(areEqual(graphManager.out(), correctOutput, threshold), "VariableChorus - constant fractional delay");
    }
    {
        // offset sine delay
        const Buffer input {8,7,6,5,4,3,2,1};
        const int framesPerBuffer = input.size();

        Constant dryGain(0);
        Constant wetGain(1);
        Constant masterGain(1);
        Constant baseDelay(1./sampleRate);
        Constant depth(1./sampleRate);
        Constant modulationRate(2.*sampleRate/framesPerBuffer);

        const double maxBaseDelay = baseDelay.value();
        const double maxDepth = depth.value();
        const double maxRate = modulationRate.value();

        // delay (in samples)
        // 1,2,1,0,1,2,1,0

        const Buffer correctOutput {0,0,7,5,5,5,3,1};

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(table,false); //one shot

        VariableChorus chorus(tabPlay, dryGain, masterGain, wavetableSize, InterpolationStrategy::linear, InterpolationStrategy::linear, antiAliasing);

        LookupTable sineTable(framesPerBuffer, InterpolationStrategy::linear);
        GenerateWavetable(WaveShape::SINE,sineTable);
        chorus.CreateNewTapWithWaveform(wetGain, baseDelay, depth, modulationRate, sineTable, maxBaseDelay, maxDepth, maxRate);

        GraphManager graphManager(chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        log.Record(areEqual(graphManager.out(), correctOutput, threshold), "VariableChorus - offset sine delay");

    }
    {
        // fractional offset sine delay
        const Buffer input {8,7,6,5,4,3,2,1};
        const int framesPerBuffer = input.size();

        Constant dryGain(0);
        Constant masterGain(1);
        Constant wetGain(1);
        Constant baseDelay(1./sampleRate);
        Constant depth(0.5/sampleRate);
        Constant modulationRate(2.*sampleRate/framesPerBuffer);

        const double maxBaseDelay = baseDelay.value();
        const double maxDepth = depth.value();
        const double maxRate = modulationRate.value();

        // delay (in samples)
        // 1.0,1.5,1.0,0.5, 1.0,1.5,1.0,0.5

        const Buffer correctOutput {0,4,7,5.5, 5,4.5,3,1.5};

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(table,false); //one shot

        VariableChorus chorus(tabPlay, dryGain, masterGain, wavetableSize, InterpolationStrategy::linear, InterpolationStrategy::linear, antiAliasing);

        LookupTable sineTable(framesPerBuffer, InterpolationStrategy::linear);
        GenerateWavetable(WaveShape::SINE,sineTable);
        chorus.CreateNewTapWithWaveform(wetGain, baseDelay, depth, modulationRate, sineTable, maxBaseDelay, maxDepth, maxRate);

        GraphManager graphManager(chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        log.Record(areEqual(graphManager.out(), correctOutput, threshold), "VariableChorus - fractional offset sine delay");

    }
    {
        // fractional offset sine delay
        // variable baseDelay
        // variable depth

        const Buffer input {8,7,6,5,4,3,2,1};
        const int framesPerBuffer = input.size();

        Constant dryGain(0);
        Constant wetGain(1);
        Constant masterGain(1);
        Constant modulationRate(2.*sampleRate/framesPerBuffer);

        const double maxRate = modulationRate.value();

        const Buffer baseDelayValues
        {
            0.0/sampleRate,
            0.1/sampleRate,
            0.2/sampleRate,
            0.3/sampleRate,
            0.4/sampleRate,
            0.5/sampleRate,
            0.6/sampleRate,
            0.7/sampleRate
        };
        const double maxBaseDelay = * std::max_element (baseDelayValues.begin(), baseDelayValues.end());
        LookupTable baseDelayTable(baseDelayValues, InterpolationStrategy::linear);
        TabPlay baseDelay(baseDelayTable, false/*one-shot*/);

        // all the depth values at the zero-crossings
        // don't have any effect on the results since
        // depth * 0 = 0
        const Buffer depthValues
        {
            9.63/sampleRate, // zero-crossing
            0.2 /sampleRate,
            7.25/sampleRate, // zero-crossing
            0.1 /sampleRate,
            3.11/sampleRate, // zero-crossing
            0.3 /sampleRate,
            4.23/sampleRate, // zero-crossing
            0.5 /sampleRate
        };
        const Buffer instantDepth // the value added to base delay
        {
            0, // zero-crossing
            0.2 /sampleRate,
            0, // zero-crossing
            0.1 /sampleRate,
            0, // zero-crossing
            0.3 /sampleRate,
            0, // zero-crossing
            0.5 /sampleRate
        };
        const double maxDepth = * std::max_element (instantDepth.begin(), instantDepth.end());
        LookupTable depthTable(depthValues, InterpolationStrategy::linear);
        TabPlay depth(depthTable, false/*one-shot*/);

        // modulation (in samples = depth * unit sine)
        // 0, 0.2, 0, -0.1,  0, 0.3, 0, -0.5

        // input 8,7,6,5,4,3,2,1
        // delay (in samples = depth + modulation)
        // 0,0.3,0.2,0.2 0.4,0.8,0.6,0.2
        const Buffer correctOutput {8,7.3,6.2,5.2, 4.4,3.8,2.6,1.2};

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(table,false); //one shot

        VariableChorus chorus(tabPlay, dryGain, masterGain, wavetableSize, InterpolationStrategy::linear, InterpolationStrategy::linear, antiAliasing);

        LookupTable sineTable(framesPerBuffer, InterpolationStrategy::linear);
        GenerateWavetable(WaveShape::SINE,sineTable);
        chorus.CreateNewTapWithWaveform(wetGain, baseDelay, depth, modulationRate, sineTable, maxBaseDelay, maxDepth, maxRate);

        GraphManager graphManager(chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        log.Record(areEqual(graphManager.out(), correctOutput, threshold), "VariableChorus - fractional offset sine delay. variable base delay and depth.");

    }
    {
        // multiple taps
        const Buffer input {8,7,6,5,4,3,2,1};
        const int framesPerBuffer = input.size();

        Constant dryGain(1);
        Constant masterGain(1);
        Constant wetGain(1.);

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(table,false); //one shot

        LookupTable sineTable(framesPerBuffer, InterpolationStrategy::linear);
        GenerateWavetable(WaveShape::SINE,sineTable);
        VariableChorus chorus(tabPlay, dryGain, masterGain, wavetableSize, InterpolationStrategy::linear, InterpolationStrategy::linear, antiAliasing);

        std::list<Constant> baseDelays;
        std::list<Constant> depths;
        std::list<Constant> modulationRates;

        {
            // constant single-sample delay
            // out 0,8,7,6,5,4,3,2
            baseDelays.emplace_back(1./sampleRate);
            depths.emplace_back(0);
            modulationRates.emplace_back(0);
            const double maxBaseDelay = baseDelays.back().value();
            const double maxDepth = depths.back().value();
            const double maxFrequency = modulationRates.back().value();
            chorus.CreateNewTapWithWaveform(wetGain, baseDelays.back(), depths.back(), modulationRates.back(), sineTable, maxBaseDelay, maxDepth, maxFrequency);
        }

        {
            // constant fractional delay
            // out 2.00, 7.75, 6.75, 5.75, 4.75, 3.75, 2.75, 1.75
            baseDelays.emplace_back(0.75/sampleRate);
            depths.emplace_back(0);
            modulationRates.emplace_back(0);
            const double maxBaseDelay = baseDelays.back().value();
            const double maxDepth = depths.back().value();
            const double maxFrequency = modulationRates.back().value();
            chorus.CreateNewTapWithWaveform(wetGain, baseDelays.back(), depths.back(), modulationRates.back(), sineTable, maxBaseDelay, maxDepth, maxFrequency);
        }

        {
            // offset sine delay
            // (delay in samples = 1,2,1,0,1,2,1,0)
            // out 0 0 7 5 5 5 3 1
            baseDelays.emplace_back(1./sampleRate);
            depths.emplace_back(1./sampleRate);
            modulationRates.emplace_back(2.*sampleRate/framesPerBuffer);
            const double maxBaseDelay = baseDelays.back().value();
            const double maxDepth = depths.back().value();
            const double maxFrequency = modulationRates.back().value();
            chorus.CreateNewTapWithWaveform(wetGain, baseDelays.back(), depths.back(), modulationRates.back(), sineTable, maxBaseDelay, maxDepth, maxFrequency);
        }

        //     8,    7,    6,    5,    4,    3,    2,    1
        // +   0,    8,    7,    6,    5,    4,    3,    2
        // +   2, 7.75, 6.75, 5.75, 4.75, 3.75, 2.75, 1.75
        // +   0     0,    7,    5,    5,    5,    3,    1
        //    --------------------------------------------
        //    10,22.75,26.75,21.75,18.75,15.75,10.75, 5.75

        const Buffer correctOutput {10,22.75,26.75,21.75,18.75,15.75,10.75,5.75};

        GraphManager graphManager(chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        log.Record(areEqual(graphManager.out(), correctOutput, threshold), "VariableChorus - multiple taps");
    }
    {
        const auto message = "VariableChorus - anti-aliasing filter impulse response 1";

        const double AA_filter_test_sample_rate {48000};

        const double bandedge_attenuation_dB = -1;
        const double stopband_attenuation_dB = -90;
        const double minimum_f_edge_over_f_stop = 0.79;

        // these are not actually true but they will determine the max relative frequency used to design the AA filter
        const double maxDepth = 0.0015;
        const double maxRate = 1;

        Constant baseDelay(0);
        Constant dryGain(0);
        Constant wetGain(1);
        Constant masterGain(1);
        Constant depth(0);
        Constant modulationRate(0);

        const double maxBaseDelay = baseDelay.value();

        const Buffer input {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
        const int framesPerBuffer = input.size();
        const Buffer correctOutput
        {
            0.601419680003594, 0.60538045638717, -0.282559298712039, 0.069769767118270, 0.055468591677554,
            -0.114495969039696, 0.126853323879559, -0.109631540233947, 0.076957294826467, -0.039707526069393,
            0.005491661411871, 0.021110220171676, -0.038104138176122, 0.045507540277420, -0.044723537686077,
            0.037937653458881, -0.027594771155773, 0.015993344679227, -0.005012641396656, -0.004030034989331
        };

        LookupTable table (input, InterpolationStrategy::linear);
        TabPlay tabPlay (table, false);

        VariableChorus chorus (tabPlay, dryGain, masterGain, wavetableSize, InterpolationStrategy::linear, InterpolationStrategy::linear, true /*AA*/);
        chorus.SetAntialiasingFilterParameters (bandedge_attenuation_dB, stopband_attenuation_dB, minimum_f_edge_over_f_stop);

        LookupTable sineTable (framesPerBuffer, InterpolationStrategy::linear);
        GenerateWavetable (WaveShape::SINE,sineTable);
        chorus.CreateNewTapWithWaveform (wetGain, baseDelay, depth, modulationRate, sineTable, maxBaseDelay, maxDepth, maxRate);

        GraphManager graphManager (chorus);
        graphManager.PrepareToPlay (AA_filter_test_sample_rate, framesPerBuffer);

        log.Record (areEqual (graphManager.out(), correctOutput, threshold), message);
    }
    {
        const auto message = "VariableChorus - anti-aliasing filter impulse response 2";

        const double AA_filter_test_sample_rate {96000};

        const double bandedge_attenuation_dB = -1.3;
        const double stopband_attenuation_dB = -80;
        const double minimum_f_edge_over_f_stop = 0.70;

        // these are not actually true but they will determine the max relative frequency used to design the AA filter
        const double maxDepth = 0.001;
        const double maxRate = 5;

        Constant baseDelay (0);
        Constant dryGain (0);
        Constant wetGain (1);
        Constant masterGain (1);
        Constant depth (0);
        Constant modulationRate (0);

        const double maxBaseDelay = baseDelay.value();

        const Buffer input {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
        const int framesPerBuffer = input.size();
        const Buffer correctOutput
        {
            0.296439048849259, 0.683241168033972, 0.203024002104040, -0.283980653628491, 0.088908943363754,
            0.076928686579635, -0.116816011659683, 0.065678052409976, 0.002871219391557, -0.039677464055649,
            0.037277073092002, -0.014694901993636, -0.005940741700638, 0.013692594950153, -0.010024252291409,
            0.002285391861422, 0.003209884466204, -0.004335534127015, 0.002452312221755, -0.000024712770825
        };

        LookupTable table (input, InterpolationStrategy::linear);
        TabPlay tabPlay (table, false);

        VariableChorus chorus (tabPlay, dryGain, masterGain, wavetableSize, InterpolationStrategy::linear, InterpolationStrategy::linear, true /*AA*/);
        chorus.SetAntialiasingFilterParameters (bandedge_attenuation_dB, stopband_attenuation_dB, minimum_f_edge_over_f_stop);

        LookupTable sineTable (framesPerBuffer, InterpolationStrategy::linear);
        GenerateWavetable (WaveShape::SINE,sineTable);
        chorus.CreateNewTapWithWaveform (wetGain, baseDelay, depth, modulationRate, sineTable, maxBaseDelay, maxDepth, maxRate);

        GraphManager graphManager (chorus);
        graphManager.PrepareToPlay (AA_filter_test_sample_rate, framesPerBuffer);

        log.Record (areEqual (graphManager.out(), correctOutput, threshold), message);
    }
    {
        // SetAntialiasingFilterParameters rejects invalid values
        Constant input (0);
        Constant dryGain (1);
        Constant masterGain (1);
        VariableChorus chorus (input, dryGain, masterGain, wavetableSize, InterpolationStrategy::linear, InterpolationStrategy::linear, true /*AA*/);

        auto throwsInvalidArgument = [&chorus] (double bandedge_attenuation_dB,
                                                double stopband_attenuation_dB,
                                                double minimum_f_edge_over_f_stop)
        {
            try
            {
                chorus.SetAntialiasingFilterParameters (bandedge_attenuation_dB,
                                                        stopband_attenuation_dB,
                                                        minimum_f_edge_over_f_stop);
            }
            catch (std::invalid_argument const &)
            {
                return true;
            }
            return false;
        };

        const double nan {std::numeric_limits<double>::quiet_NaN()};

        {
            const auto message
            {"VariableChorus - SetAntialiasingFilterParameters: don't throw for valid values (the defaults)"};

            log.Record (! throwsInvalidArgument (-1, -90, 0.79), message);
        }
        {
            const auto message
            {"VariableChorus - SetAntialiasingFilterParameters: throw std::invalid_argument when an attenuation is zero, positive or NaN"};

            log.Record (throwsInvalidArgument ( 0,  -90, 0.79) &&
                        throwsInvalidArgument (-1,    1, 0.79) &&
                        throwsInvalidArgument (nan, -90, 0.79),
                        message);
        }
        {
            const auto message
            {"VariableChorus - SetAntialiasingFilterParameters: throw std::invalid_argument when minimum_f_edge_over_f_stop is 0, 1 or NaN"};

            log.Record (throwsInvalidArgument (-1, -90, 0) &&
                        throwsInvalidArgument (-1, -90, 1) &&
                        throwsInvalidArgument (-1, -90, nan),
                        message);
        }
    }

    // For the partial block and repeated-PrepareToPlay tests below. The delay
    // sweeps between 7.5 and 22.5 samples at fs.
    static constexpr double fs {100}; // sample rate or starting sample rate
    static constexpr int fpb {64}; // framesPerBuffer or startingFramesPerBuffer
    static constexpr double baseDelayInSeconds {0.15};
    static constexpr double depthInSeconds {0.075};
    static constexpr double rateInHz {1.3};
    // The two copies compute the same thing, so their output must match exactly.
    static constexpr double exactly {0};

    // With anti-aliasing on, so its filter is tested too.
    struct VariableChorusGraph
    {
        // length: the most samples the comparison will render.
        explicit VariableChorusGraph (int length)
        :table {ramp (length), InterpolationStrategy::linear}
        {
            chorus.CreateNewTap (tapGain, baseDelay, depth, rate,
                                 baseDelayInSeconds, depthInSeconds, rateInHz);
        }

        LookupTable table;
        TabPlay input {table, false};
        Constant dryGain {0.5};
        Constant tapGain {0.5};
        Constant masterGain {1};
        Constant baseDelay {baseDelayInSeconds};
        Constant depth {depthInSeconds};
        Constant rate {rateInHz};
        VariableChorus chorus {input, dryGain, masterGain,
                               wavetableSize, InterpolationStrategy::linear,
                               InterpolationStrategy::linear, true};
        GraphManager graphManager {chorus};
    };

    // Calling GraphManager::out with partial block sizes
    {
        const std::vector<int> partialBlockSizes
        {
            fpb / 3,  // part of a block
            fpb,      // a full block between partial ones
            fpb / 9,  // a smaller part
            1,        // a single sample
            fpb - 1   // one short of a full block
        };
        const bool result {rendersSameInPartialBlocks<VariableChorusGraph> (
            {.partialBlockSizes = partialBlockSizes,
             .framesPerBuffer = fpb, .sampleRate = fs}, exactly)};
        log.Record (result, "VariableChorus - partial blocks");
    }

    // Calling PrepareToPlay again with new sample rate and/or block size

    static constexpr int prepareToPlayTestsBlocks {4}; // full blocks rendered before and after PrepareToPlay
    {
        // PrepareToPlay again, new sample rate
        const bool result {rendersSameAfterChangingSampleRate<VariableChorusGraph> (
            {.startingSampleRate = fs, .newSampleRate = 2 * fs,
             .framesPerBuffer = fpb, .blocks = prepareToPlayTestsBlocks},
            exactly)};
        log.Record (result, "VariableChorus - PrepareToPlay again, new sample rate");
    }
    {
        // PrepareToPlay again, larger block size
        const bool result {rendersSameAfterChangingBlockSize<VariableChorusGraph> (
            {.startingFramesPerBuffer = fpb, .newFramesPerBuffer = 2 * fpb,
             .sampleRate = fs, .blocks = prepareToPlayTestsBlocks},
            exactly)};
        log.Record (result, "VariableChorus - PrepareToPlay again, larger block size");
    }
    {
        // PrepareToPlay again, smaller block size
        const bool result {rendersSameAfterChangingBlockSize<VariableChorusGraph> (
            {.startingFramesPerBuffer = fpb, .newFramesPerBuffer = fpb / 4,
             .sampleRate = fs, .blocks = prepareToPlayTestsBlocks},
            exactly)};
        log.Record (result, "VariableChorus - PrepareToPlay again, smaller block size");
    }
    {
        // PrepareToPlay again, higher sample rate, larger block size.
        // The longest delay and the block both grow, so the ring buffer grows
        // (87 to 173 samples).
        const bool result {rendersSameAfterChangingSampleRateAndBlockSize<VariableChorusGraph> (
            {.startingSampleRate = fs, .newSampleRate = 2 * fs,
             .startingFramesPerBuffer = fpb, .newFramesPerBuffer = 2 * fpb,
             .blocks = prepareToPlayTestsBlocks},
            exactly)};
        log.Record (result, "VariableChorus - PrepareToPlay again, higher sample rate, larger block size");
    }
    {
        // PrepareToPlay again, higher sample rate, smaller block size.
        // The longest delay grows but the block shrinks more, so the ring
        // buffer shrinks (87 to 61 samples).
        const bool result {rendersSameAfterChangingSampleRateAndBlockSize<VariableChorusGraph> (
            {.startingSampleRate = fs, .newSampleRate = 2 * fs,
             .startingFramesPerBuffer = fpb, .newFramesPerBuffer = fpb / 4,
             .blocks = prepareToPlayTestsBlocks},
            exactly)};
        log.Record (result, "VariableChorus - PrepareToPlay again, higher sample rate, smaller block size");
    }
    {
        // PrepareToPlay again, lower sample rate, larger block size.
        // The longest delay shrinks but the block grows more, so the ring
        // buffer grows (87 to 140 samples).
        const bool result {rendersSameAfterChangingSampleRateAndBlockSize<VariableChorusGraph> (
            {.startingSampleRate = fs, .newSampleRate = fs / 2,
             .startingFramesPerBuffer = fpb, .newFramesPerBuffer = 2 * fpb,
             .blocks = prepareToPlayTestsBlocks},
            exactly)};
        log.Record (result, "VariableChorus - PrepareToPlay again, lower sample rate, larger block size");
    }
    {
        // PrepareToPlay again, lower sample rate, smaller block size.
        // The longest delay and the block both shrink, so the ring buffer
        // shrinks (87 to 28 samples).
        const bool result {rendersSameAfterChangingSampleRateAndBlockSize<VariableChorusGraph> (
            {.startingSampleRate = fs, .newSampleRate = fs / 2,
             .startingFramesPerBuffer = fpb, .newFramesPerBuffer = fpb / 4,
             .blocks = prepareToPlayTestsBlocks},
            exactly)};
        log.Record (result, "VariableChorus - PrepareToPlay again, lower sample rate, smaller block size");
    }
}

#endif
