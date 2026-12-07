// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef VariableLowpassFirstOrder_Tests_hpp
#define VariableLowpassFirstOrder_Tests_hpp

#include "../helper_functions.hpp"
#include <LST/GraphManager.hpp>
#include <LST/filters/VariableLowpassFirstOrder.hpp>
#include <LST/math/Constant.hpp>
#include <LST/sampling/LookupTable.hpp>
#include <LST/sampling/table_lookup/TabPlay.hpp>

void TestVariableLowpassFirstOrder (TestLog & log, const double threshold)
{
    {
        const auto message = "VariableLowpassFirstOrder - fixed cutoff, fc = fs/4";

        const double sampleRate {48000};
        Constant cutoff {sampleRate/4.};

        const Buffer impulse {1,0,0,0};
        const int framesPerBuffer = impulse.size();

        const Buffer correctOutput {0.5, 0.5, 0, 0};

        LookupTable table {impulse, InterpolationStrategy::linear};
        TabPlay inputTable {table, false};
        VariableLowpassFirstOrder filter {inputTable, cutoff};
        GraphManager graphManager {filter};
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

        auto out = graphManager.out();
        log.Record (areEqual (out, correctOutput, threshold), message);
    }
    {
        const auto message = "VariableLowpassFirstOrder - fixed cutoff";

        Constant cutoff {15397};
        const double sampleRate {48000};

        const Buffer impulse
        {
            1,0,0,0,0,
            0,0,0,0,0,
            0,0,0,0,0,
            0,0,0,0,0
        };
        const int framesPerBuffer = impulse.size();

        const Buffer correctOutput
        {
            0.613035252271260,
            0.474446063487945,
            -0.107258260950932,
            0.024247929169530,
            -0.005481741581467,
            0.001239260085094,
            -0.000280160152697,
            0.000063335947073,
            -0.000014318389510,
            0.000003236965541,
            -0.000000731782433,
            0.000000165434424,
            -0.000000037399844,
            0.000000008455002,
            -0.000000001911426,
            0.000000000432117,
            -0.000000000097689,
            0.000000000022085,
            -0.000000000004993,
            0.000000000001129
        };

        LookupTable table {impulse, InterpolationStrategy::linear};
        TabPlay inputTable {table, false};
        VariableLowpassFirstOrder filter {inputTable, cutoff};
        GraphManager graphManager {filter};
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

        auto out = graphManager.out();
        log.Record (areEqual (out, correctOutput, threshold), message);
    }
    {
        const auto message = "VariableLowpassFirstOrder - variable cutoff";

        double fc_start {900};
        double fc_end   {2000};

        const double sampleRate {48000};

        const Buffer impulse
        {
            1,0,0,0,0,
            0,0,0,0,0,
            0,0,0,0,0,
            0,0,0,0,0
        };

        LookupTable ramp {impulse.size(), InterpolationStrategy::linear};
        GenerateRampTable (ramp, fc_start, fc_end);
        TabPlay cutoff {ramp, false};

        const int framesPerBuffer = impulse.size();

        // calculated using Direct Form I
        const Buffer correctOutput_DF_I
        {
            0.055688937473615,
            0.108028618744632,
            0.094613545125936,
            0.082264421412999,
            0.071008743749717,
            0.060848419330069,
            0.051763177838362,
            0.043714248262990,
            0.036648117814398,
            0.030500212169607,
            0.025198363917788,
            0.020665966498688,
            0.016824741895085,
            0.013597079961028,
            0.010907934036020,
            0.008686280346820,
            0.006866167006926,
            0.005387391967937,
            0.004195858181819,
            0.003243658895802
        };

        // calculated using Direct Form II transposed
        const Buffer correctOutput_DF_II_transposed
        {
            0.055688937473615,
            0.105175359433349,
            0.092785740415076,
            0.081263538679109,
            0.070656880920290,
            0.060989383566373,
            0.052262684705556,
            0.044459374171238,
            0.037546151555987,
            0.031477054744781,
            0.026196620875656,
            0.021642865386323,
            0.017749990930706,
            0.014450764548959,
            0.011678526915624,
            0.009368820481945,
            0.007460642955528,
            0.005897348285616,
            0.004627228955254,
            0.003603821030027
        };

        LookupTable table {impulse, InterpolationStrategy::linear};
        TabPlay inputTable {table, false};
        VariableLowpassFirstOrder filter {inputTable, cutoff};
        GraphManager graphManager {filter};
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

        auto out = graphManager.out();
        log.Record (areEqual (out, correctOutput_DF_II_transposed, threshold), message);
    }
    {
        const auto message = "VariableLowpassFirstOrder - PrepareToPlay called again, same parameters";

        const double sampleRate {48000};
        Constant cutoff {sampleRate/4.};

        const Buffer impulse {1,0,0,0};
        const int framesPerBuffer = impulse.size();

        const Buffer correctOutput {0.5, 0.5, 0, 0};

        LookupTable table {impulse, InterpolationStrategy::linear};
        TabPlay inputTable {table, false};
        VariableLowpassFirstOrder filter {inputTable, cutoff};
        GraphManager graphManager {filter};
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

        auto out = graphManager.out();

        // PrepareToPlay called again with the same parameters
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

        auto const & out2 = graphManager.out();

        log.Record (areEqual (out,  correctOutput, threshold) &&
                    areEqual (out2, correctOutput, threshold),
                    message);
    }
    {
        const auto message = "VariableLowpassFirstOrder - PrepareToPlay called again with new sample rate, same buffer size";

        Constant cutoff {9132};

        const double sampleRate1 {96000};
        const double sampleRate2 {48000};

        const Buffer impulse
        {
            1,0,0,0,0,
            0,0,0,0,0,
            0,0,0,0,0,
            0,0,0,0,0
        };
        const int framesPerBuffer = impulse.size();

        const Buffer correctOutput1
        {
            0.235514969605616,
            0.360095337394564,
            0.190479652511354,
            0.100758033367954,
            0.053297983035604,
            0.028193037326262,
            0.014913272668293,
            0.007888674749906,
            0.004172872762001,
            0.002207324758579,
            0.001167608711726,
            0.000617630051219,
            0.000326707805738,
            0.000172818647862,
            0.000091415890665,
            0.000048356269242,
            0.000025579018680,
            0.000013530535066,
            0.000007157247957,
            0.000003785969887
        };
        const Buffer correctOutput2
        {
            0.405026827194448,
            0.481960192894494,
            0.091546577370331,
            0.017388937824699,
            0.003302965193860,
            0.000627386168254,
            0.000119169709947,
            0.000022635850912,
            0.000004299597161,
            0.000000816692768,
            0.000000155127807,
            0.000000029465960,
            0.000000005596951,
            0.000000001063120,
            0.000000000201936,
            0.000000000038357,
            0.000000000007286,
            0.000000000001384,
            0.000000000000263,
            0.000000000000050
        };

        LookupTable table {impulse, InterpolationStrategy::linear};
        TabPlay inputTable {table, false};
        VariableLowpassFirstOrder filter {inputTable, cutoff};
        GraphManager graphManager {filter};

        graphManager.PrepareToPlay (sampleRate1, framesPerBuffer);
        auto out1 = graphManager.out();

        // PrepareToPlaty called again with new sample rate, same buffer size
        graphManager.PrepareToPlay (sampleRate2, framesPerBuffer);
        auto const & out2 = graphManager.out();

        log.Record (areEqual (out1, correctOutput1, threshold) &&
                    areEqual (out2, correctOutput2, threshold),
                    message);
    }
    {
        const auto message = "VariableLowpassFirstOrder - PrepareToPlay called again with new buffer size, same sample rate";

        Constant cutoff {9132};

        const double sampleRate {96000};

        const Buffer impulse
        {
            1,0,0,0,0,
            0,0,0,0,0,
            0,0,0,0,0,
            0,0,0,0,0
        };
        const int framesPerBuffer1 = {10};
        const int framesPerBuffer2 = {18};

        const Buffer correctOutput1
        {
            0.235514969605616,
            0.360095337394564,
            0.190479652511354,
            0.100758033367954,
            0.053297983035604,
            0.028193037326262,
            0.014913272668293,
            0.007888674749906,
            0.004172872762001,
            0.002207324758579
        };
        const Buffer correctOutput2
        {
            0.235514969605616,
            0.360095337394564,
            0.190479652511354,
            0.100758033367954,
            0.053297983035604,
            0.028193037326262,
            0.014913272668293,
            0.007888674749906,
            0.004172872762001,
            0.002207324758579,
            0.001167608711726,
            0.000617630051219,
            0.000326707805738,
            0.000172818647862,
            0.000091415890665,
            0.000048356269242,
            0.000025579018680,
            0.000013530535066
        };

        LookupTable table {impulse, InterpolationStrategy::linear};
        TabPlay inputTable {table, false};
        VariableLowpassFirstOrder filter {inputTable, cutoff};
        GraphManager graphManager {filter};

        graphManager.PrepareToPlay (sampleRate, framesPerBuffer1);
        auto out1 = graphManager.out();

        // PrepareToPlaty called again with new buffer size, same sample rate
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer2);
        auto const & out2 = graphManager.out();

        log.Record (areEqual (out1, correctOutput1, threshold) &&
                    areEqual (out2, correctOutput2, threshold),
                    message);
    }
    {
        const auto message = "VariableLowpassFirstOrder - full buffer, partial buffer";

        Constant cutoff {15397};
        const double sampleRate {48000};

        const Buffer impulse
        {
            1,0,0,0,0,
            0,0,0,0,0,
            0,0,0,0,0,
            0,0,0,0,0
        };
        const int fullBufferSize = 16;
        const int partialBufferSize = 4;

        const Buffer correctOutput1
        {
            0.613035252271260,
            0.474446063487945,
            -0.107258260950932,
            0.024247929169530,
            -0.005481741581467,
            0.001239260085094,
            -0.000280160152697,
            0.000063335947073,
            -0.000014318389510,
            0.000003236965541,
            -0.000000731782433,
            0.000000165434424,
            -0.000000037399844,
            0.000000008455002,
            -0.000000001911426,
            0.000000000432117
        };

        const Buffer correctOutput2
        {
            -0.000000000097689,
            0.000000000022085,
            -0.000000000004993,
            0.000000000001129
        };

        LookupTable table {impulse, InterpolationStrategy::linear};
        TabPlay inputTable {table, false};
        VariableLowpassFirstOrder filter {inputTable, cutoff};
        GraphManager graphManager {filter};
        graphManager.PrepareToPlay (sampleRate, fullBufferSize);

        auto out = graphManager.out();
        auto const & out2 = graphManager.out(1, partialBufferSize);

        log.Record (areEqual (out,  correctOutput1, threshold) &&
                    areEqual (out2, correctOutput2, partialBufferSize, threshold),
                    message);
    }
    {
        const auto message = "VariableLowpassFirstOrder - partial buffer, full buffer";

        Constant cutoff {15397};
        const double sampleRate {48000};

        const Buffer impulse
        {
            1,0,0,0,0,
            0,0,0,0,0,
            0,0,0,0,0,
            0,0,0,0,0
        };
        const int fullBufferSize = 16;
        const int partialBufferSize = 4;

        const Buffer correctOutput1
        {
            0.613035252271260,
            0.474446063487945,
            -0.107258260950932,
            0.024247929169530,
        };
        const Buffer correctOutput2
        {
            -0.005481741581467,
            0.001239260085094,
            -0.000280160152697,
            0.000063335947073,
            -0.000014318389510,
            0.000003236965541,
            -0.000000731782433,
            0.000000165434424,
            -0.000000037399844,
            0.000000008455002,
            -0.000000001911426,
            0.000000000432117,
            -0.000000000097689,
            0.000000000022085,
            -0.000000000004993,
            0.000000000001129
        };

        LookupTable table {impulse, InterpolationStrategy::linear};
        TabPlay inputTable {table, false};
        VariableLowpassFirstOrder filter {inputTable, cutoff};
        GraphManager graphManager {filter};
        graphManager.PrepareToPlay (sampleRate, fullBufferSize);

        auto out = graphManager.out(1, partialBufferSize);
        auto const & out2 = graphManager.out();

        log.Record (areEqual (out,  correctOutput1, partialBufferSize, threshold) &&
                    areEqual (out2, correctOutput2, threshold),
                    message);
    }
}
#endif
