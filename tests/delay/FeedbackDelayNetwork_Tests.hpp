// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef FeedbackDelayNetwork_Tests_hpp
#define FeedbackDelayNetwork_Tests_hpp

#include "../equality_tests.hpp"
#include "../partial_block_and_prepare_checks.hpp"
#include <LST/delay/FeedbackDelayNetwork.hpp>
#include <LST/sampling/LookupTable.hpp>
#include <LST/sampling/table_lookup/TabPlay.hpp>

void TestFeedbackDelayNetwork (TestLog & log, const double threshold)
{
    {
        // single-sample delay
        const double sampleRate = 48000;

        LookupTable inputTable {{4,3,2,1}, InterpolationStrategy::linear};
        const int framesPerBuffer = inputTable.size();
        TabPlay input{inputTable,false};

        const Buffer inputGains {1.};
        const Buffer delayTimes {1./sampleRate};
        const Buffer delayMixdownGains {1.};
        const std::vector<Buffer> feedbackMatrix{{0}};
        const double wetDryMix = 1.;
        const double masterGain = 1.;

        const Buffer correctOutput {0,4,3,2,  1,0,0,0};

        FeedbackDelayNetwork fdn (input, inputGains, delayTimes, feedbackMatrix, delayMixdownGains, wetDryMix, masterGain, InterpolationStrategy::linear);

        GraphManager graphManager(fdn);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        auto output = graphManager.out();
        auto const & output2 = graphManager.out();
        output.append (output2);

        log.Record(areEqual(output, correctOutput, threshold), "FeedbackDelayNetwork - single-sample delay, the minimum amount)");
    }
    {
        // single-sample delay, wet/dry mix = 0.5;
        const double sampleRate = 48000;

        LookupTable inputTable {{4,3,2,1}, InterpolationStrategy::linear};
        const int framesPerBuffer = inputTable.size();
        TabPlay input{inputTable,false};

        const Buffer inputGains {1.};
        const Buffer delayTimes {1./sampleRate};
        const Buffer delayMixdownGains {1.};
        const std::vector<Buffer> feedbackMatrix{{0}};
        const double wetDryMix = 0.5;
        const double masterGain = 1.;

        const Buffer correctOutput {2,3.5,2.5,1.5,  0.5,0,0,0};

        FeedbackDelayNetwork fdn(input, inputGains, delayTimes, feedbackMatrix, delayMixdownGains, wetDryMix, masterGain, InterpolationStrategy::linear);

        GraphManager graphManager(fdn);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        auto output = graphManager.out();
        auto const & output2 = graphManager.out();
        output.append (output2);

        log.Record(areEqual(output, correctOutput, threshold), "FeedbackDelayNetwork - wet/dry mix");
    }
    {
        // single-sample delay, test master gain (= 2)
        const double sampleRate = 48000;

        LookupTable inputTable {{4,3,2,1}, InterpolationStrategy::linear};
        const int framesPerBuffer = inputTable.size();
        TabPlay input{inputTable,false};

        const Buffer inputGains {1.};
        const Buffer delayTimes {1./sampleRate};
        const Buffer delayMixdownGains {1.};
        const std::vector<Buffer> feedbackMatrix{{0}};
        const double wetDryMix = 1.;
        const double masterGain = 2.;

        const Buffer correctOutput {0,8,6,4,  2,0,0,0};

        FeedbackDelayNetwork fdn(input, inputGains, delayTimes, feedbackMatrix, delayMixdownGains, wetDryMix, masterGain, InterpolationStrategy::linear);

        GraphManager graphManager(fdn);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        auto output = graphManager.out();
        auto const & output2 = graphManager.out();
        output.append (output2);

        log.Record(areEqual(output, correctOutput, threshold), "FeedbackDelayNetwork - master gain");
    }
    {
        // 1-sample delay and 2-sample delay
        const double sampleRate = 48000;

        LookupTable inputTable {{4,3,2,1}, InterpolationStrategy::linear};
        const int framesPerBuffer = inputTable.size();
        TabPlay input{inputTable,false};

        const Buffer inputGains {1., 1.};
        const Buffer delayTimes {1./sampleRate, 2./sampleRate};
        const Buffer delayMixdownGains {1., 1.};
        const std::vector<Buffer> feedbackMatrix
        {
            {0,0},
            {0,0}
        };
        const double wetDryMix = 1.;
        const double masterGain = 1.;

        const Buffer correctOutput {0,4,7,5,  3,1,0,0};

        FeedbackDelayNetwork fdn(input, inputGains, delayTimes, feedbackMatrix, delayMixdownGains, wetDryMix, masterGain, InterpolationStrategy::linear);

        GraphManager graphManager(fdn);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        auto output = graphManager.out();
        auto const & output2 = graphManager.out();
        output.append (output2);

        log.Record(areEqual(output, correctOutput, threshold), "FeedbackDelayNetwork - 2 delays, no feedback.");
    }
    {
        // 1-sample delay and 2-sample delay, plus feedback
        const double sampleRate = 48000;

        LookupTable inputTable {{4,3,2,1}, InterpolationStrategy::linear};
        const int framesPerBuffer = inputTable.size();
        TabPlay input{inputTable,false};

        const Buffer inputGains {1., 1.};
        const Buffer delayTimes {1./sampleRate, 2./sampleRate};
        const Buffer delayMixdownGains {1., 1.};
        const std::vector<Buffer> feedbackMatrix
        {
            {2, 5},
            {3, 4}
        };
        const double wetDryMix = 0.5;
        const double masterGain = 2.;
        // delay1[n] = 0 4 11 44 164 583 2131 7742
        // delay2[n] = 0 0 4 15 51 193 696 2521
        // out[n] = 4 7 17 60 215 776 2827 10263
        const Buffer correctOutput {4,7,17,60,  215,776,2827,10263};

        FeedbackDelayNetwork fdn(input, inputGains, delayTimes, feedbackMatrix, delayMixdownGains, wetDryMix, masterGain, InterpolationStrategy::linear);

        GraphManager graphManager(fdn);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        auto output = graphManager.out();
        auto const & output2 = graphManager.out();
        output.append (output2);

        log.Record(areEqual(output, correctOutput, threshold), "FeedbackDelayNetwork - 2 delays and feedback");
    }
    {
        // testing input gains and mixdown gains
        const double sampleRate = 48000;

        LookupTable inputTable {{1,0,0,0}, InterpolationStrategy::linear};
        const int framesPerBuffer = inputTable.size();
        TabPlay input{inputTable,false};

        const Buffer inputGains {1/2., 1/2.};
        const Buffer delayTimes {2./sampleRate, 3./sampleRate};
        const Buffer delayMixdownGains {3,4};
        const std::vector<Buffer> feedbackMatrix
        {
            {1.0, 0.5},
            {0.25, 2}
        };
        const double wetDryMix = 0.25;
        const double masterGain = 2.;
        // 1.5 0 0.75 1 0.75 0.625 2.75 0.71875

        const Buffer correctOutput {1.5, 0, 0.75, 1,   0.75, 0.625, 2.75, 0.71875};

        FeedbackDelayNetwork fdn(input, inputGains, delayTimes, feedbackMatrix, delayMixdownGains, wetDryMix, masterGain, InterpolationStrategy::linear);

        GraphManager graphManager(fdn);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        auto output = graphManager.out();
        auto const & output2 = graphManager.out();
        output.append (output2);

        log.Record(areEqual(output, correctOutput, threshold), "FeedbackDelayNetwork - input gains and mixdown gains");
    }
    {
        // generate examples. assuming integer delay.

        // two delay lines:
        // D1[n] = ig1*in[n-d1] + f11*D1[n-d1] + f12*D2[n-d1]
        // D2[n] = ig2*in[n-d2] + f21*D1[n-d2] + f22*D2[n-d2]
        // out[n] = mg * (dg * in[n] + wg * (og1*D1[n] + og2*D2[n]))

        // D is for delay.
        // fij is the feedback gain for the output from the jth delay.
        // to be fed into the ith delay.
        // ig is input gain.
        // og is output gain.
        // dg is dry gain. wg is wet gain.
        // di is the delay value in samples for Di, the ith delay.

        /*
        std::vector<double> input{4,3,2,1,0,0,0,0};
        const std::vector<double> inputGains {1., 1.};
        //const std::vector<double> delayTimes {1./sampleRate, 2./sampleRate};
        const std::vector<long> delayTimesInSamples{1, 2};
        const std::vector<double> delayMixdownGains {1., 1.};
        const std::vector<Buffer> feedbackMatrix
        {
            {2, 5},
            {3, 4}
        };
        const double wetDryMix = 0.5;
        const double masterGain = 2.;
        // 4 7 17 60 215 776 2827 10263
         */

        /*
        std::vector<double> input{1,0,0,0,0,0,0,0};
        const std::vector<double> inputGains {1/2., 1/2.};
        //const std::vector<double> delayTimes {1./sampleRate, 2./sampleRate};
        const std::vector<long> delayTimesInSamples{2,3};
        const std::vector<double> delayMixdownGains {3,4};
        const std::vector<Buffer> feedbackMatrix
        {
            {1.0, 0.5},
            {0.25, 2}
        };
        const double wetDryMix = 0.25;
        const double masterGain = 2.;
        // 1.5 0 0.75 1 0.75 0.625 2.75 0.71875

        std::vector<std::vector<double>> delayOuts(delayTimesInSamples.size());
        for( auto & eachDelayOut : delayOuts )
        {
            eachDelayOut = std::vector<double>(input.size(),0);
        }
        std::vector<double> out(input.size(),0);

        // for each sample
        for(std::size_t n=0; n<input.size(); ++n)
        {
            double wetMixdown = 0;

            // for each delay
            for(std::size_t i=0; i<delayTimesInSamples.size(); ++i)
            {
                const long delayedIndex = static_cast<long>(n) - delayTimesInSamples[i]; // size_t - long
                double total = 0;

                // nothing to do unless index >= 0
                if(delayedIndex >= 0)
                {
                    total += inputGains[i] * input[delayedIndex];
                    // for each delay history, compute contribution
                    auto const & feedbackVector = feedbackMatrix[i];
                    for(std::size_t h=0; h<delayTimesInSamples.size(); ++h)
                    {
                        total += feedbackVector[h] * delayOuts[h][delayedIndex];
                    }
                }

                delayOuts[i][n] = total;
                wetMixdown += total * delayMixdownGains[i];
            }

            out[n] = masterGain * ((1.-wetDryMix) * input[n] + wetDryMix * wetMixdown);
        }
        for(auto & eachSample : out) std::cout << eachSample << " ";
        std::cout << std::endl;
         */
    }

    // For the partial block and repeated-PrepareToPlay tests below. Neither
    // delay is a whole number of samples, so the network has to interpolate,
    // and neither fraction is a half, so the read positions are rounded (see
    // DelayTap's tests). The longer delay is longer than a block, so a delay
    // line left at its old size is too short once the sample rate doubles.
    static constexpr double fs {100}; // sample rate or starting sample rate
    static constexpr int fpb {64}; // framesPerBuffer or startingFramesPerBuffer
    static constexpr double longerDelayInSamples {80.3};
    static constexpr double shorterDelayInSamples {37.7};
    static constexpr double wetDryMix {0.5};
    static constexpr double masterGain {1};

    struct FeedbackDelayNetworkGraph
    {
        // length: the most samples the comparison will render.
        explicit FeedbackDelayNetworkGraph (int length)
        :table {ramp (length), InterpolationStrategy::linear}
        {}

        LookupTable table;
        TabPlay input {table, false};
        FeedbackDelayNetwork fdn {input,
                                  {1, 0.5}, // input gains
                                  {longerDelayInSamples / fs, shorterDelayInSamples / fs},
                                  {{0.3, -0.4}, // feedback matrix; the echoes die away
                                   {0.5, 0.2}},
                                  {0.5, 0.5}, // delay mixdown gains
                                  wetDryMix, masterGain, InterpolationStrategy::linear};
        GraphManager graphManager {fdn};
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
        const bool result {rendersSameInPartialBlocks<FeedbackDelayNetworkGraph> (
            {.partialBlockSizes = partialBlockSizes,
             .framesPerBuffer = fpb, .sampleRate = fs}, threshold)};
        log.Record (result, "FeedbackDelayNetwork - partial blocks");
    }

    // Calling PrepareToPlay again with new sample rate and/or block size

    static constexpr int prepareToPlayTestsBlocks {16}; // full blocks rendered before and after PrepareToPlay; at fpb / 4, enough to outlast the longer delay
    {
        // PrepareToPlay again, new sample rate
        const bool result {rendersSameAfterChangingSampleRate<FeedbackDelayNetworkGraph> (
            {.startingSampleRate = fs, .newSampleRate = 2 * fs,
             .framesPerBuffer = fpb, .blocks = prepareToPlayTestsBlocks},
            threshold)};
        log.Record (result, "FeedbackDelayNetwork - PrepareToPlay again, new sample rate");
    }
    {
        // PrepareToPlay again, larger block size
        const bool result {rendersSameAfterChangingBlockSize<FeedbackDelayNetworkGraph> (
            {.startingFramesPerBuffer = fpb, .newFramesPerBuffer = 2 * fpb,
             .sampleRate = fs, .blocks = prepareToPlayTestsBlocks},
            threshold)};
        log.Record (result, "FeedbackDelayNetwork - PrepareToPlay again, larger block size");
    }
    {
        // PrepareToPlay again, smaller block size
        const bool result {rendersSameAfterChangingBlockSize<FeedbackDelayNetworkGraph> (
            {.startingFramesPerBuffer = fpb, .newFramesPerBuffer = fpb / 4,
             .sampleRate = fs, .blocks = prepareToPlayTestsBlocks},
            threshold)};
        log.Record (result, "FeedbackDelayNetwork - PrepareToPlay again, smaller block size");
    }
    {
        // PrepareToPlay again, higher sample rate, larger block size.
        // The longer delay and the block both grow, so its delay line grows
        // (145 to 289 samples).
        const bool result {rendersSameAfterChangingSampleRateAndBlockSize<FeedbackDelayNetworkGraph> (
            {.startingSampleRate = fs, .newSampleRate = 2 * fs,
             .startingFramesPerBuffer = fpb, .newFramesPerBuffer = 2 * fpb,
             .blocks = prepareToPlayTestsBlocks},
            threshold)};
        log.Record (result, "FeedbackDelayNetwork - PrepareToPlay again, higher sample rate, larger block size");
    }
    {
        // PrepareToPlay again, higher sample rate, smaller block size.
        // The longer delay grows more than the block shrinks, so its delay line
        // grows (145 to 177 samples).
        const bool result {rendersSameAfterChangingSampleRateAndBlockSize<FeedbackDelayNetworkGraph> (
            {.startingSampleRate = fs, .newSampleRate = 2 * fs,
             .startingFramesPerBuffer = fpb, .newFramesPerBuffer = fpb / 4,
             .blocks = prepareToPlayTestsBlocks},
            threshold)};
        log.Record (result, "FeedbackDelayNetwork - PrepareToPlay again, higher sample rate, smaller block size");
    }
    {
        // PrepareToPlay again, lower sample rate, larger block size.
        // The longer delay shrinks but the block grows more, so its delay line
        // grows (145 to 169 samples).
        const bool result {rendersSameAfterChangingSampleRateAndBlockSize<FeedbackDelayNetworkGraph> (
            {.startingSampleRate = fs, .newSampleRate = fs / 2,
             .startingFramesPerBuffer = fpb, .newFramesPerBuffer = 2 * fpb,
             .blocks = prepareToPlayTestsBlocks},
            threshold)};
        log.Record (result, "FeedbackDelayNetwork - PrepareToPlay again, lower sample rate, larger block size");
    }
    {
        // PrepareToPlay again, lower sample rate, smaller block size.
        // The longer delay and the block both shrink, so its delay line shrinks
        // (145 to 57 samples).
        const bool result {rendersSameAfterChangingSampleRateAndBlockSize<FeedbackDelayNetworkGraph> (
            {.startingSampleRate = fs, .newSampleRate = fs / 2,
             .startingFramesPerBuffer = fpb, .newFramesPerBuffer = fpb / 4,
             .blocks = prepareToPlayTestsBlocks},
            threshold)};
        log.Record (result, "FeedbackDelayNetwork - PrepareToPlay again, lower sample rate, smaller block size");
    }
}

#endif
