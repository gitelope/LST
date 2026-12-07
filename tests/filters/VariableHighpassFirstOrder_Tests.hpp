// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef VariableHighpassFirstOrder_Tests_hpp
#define VariableHighpassFirstOrder_Tests_hpp

#include "../helper_functions.hpp"
#include <LST/GraphManager.hpp>
#include <LST/filters/VariableHighpassFirstOrder.hpp>
#include <LST/math/Constant.hpp>
#include <LST/sampling/LookupTable.hpp>
#include <LST/sampling/table_lookup/TabPlay.hpp>

void TestVariableHighpassFirstOrder (TestLog & log, const double threshold)
{
    {
        const auto message = "VariableHighpassFirstOrder - fixed cutoff, fc = fs/4";

        const double sampleRate {48000};
        Constant cutoff {sampleRate/4.};

        const Buffer impulse {1,0,0,0};
        const int framesPerBuffer = impulse.size();

        const Buffer correctOutput {0.5, -0.5, 0, 0};

        LookupTable table {impulse, InterpolationStrategy::linear};
        TabPlay inputTable {table, false};
        VariableHighpassFirstOrder filter {inputTable, cutoff};
        GraphManager graphManager {filter};
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

        auto out = graphManager.out();
        log.Record (areEqual (out, correctOutput, threshold), message);
    }
    {
        const auto message = "VariableHighpassFirstOrder - fixed cutoff";

        Constant cutoff {6943};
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
            0.671810036882913,
            -0.440962622452584,
            -0.151523608855129,
            -0.052066553652064,
            -0.017891113006655,
            -0.006147745571099,
            -0.002112488786635,
            -0.000725893552693,
            -0.000249431596122,
            -0.000085709703459,
            -0.000029451574625,
            -0.000010120152245,
            -0.000003477487461,
            -0.000001194934498,
            -0.000000410603480,
            -0.000000141091598,
            -0.000000048481905,
            -0.000000016659356,
            -0.000000005724489,
            -0.000000001967049
        };

        LookupTable table {impulse, InterpolationStrategy::linear};
        TabPlay inputTable {table, false};
        VariableHighpassFirstOrder filter {inputTable, cutoff};
        GraphManager graphManager {filter};
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

        auto out = graphManager.out();
        log.Record (areEqual (out, correctOutput, threshold), message);
    }
    {
        const auto message = "VariableHighpassFirstOrder - variable cutoff";

        double fc_start {100};
        double fc_end   {1000};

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
            0.993497481340776,
            -0.015781544205577,
            -0.015393843592183,
            -0.014927443763496,
            -0.014390111350802,
            -0.013790583718282,
            -0.013138333610736,
            -0.012443321782139,
            -0.011715746567597,
            -0.010965799090876,
            -0.010203432147653,
            -0.009438149822869,
            -0.008678823656757,
            -0.007933539746963,
            -0.007209479647553,
            -0.006512836383510,
            -0.005848765420067,
            -0.005221369078769,
            -0.004633711732337,
            -0.004087862178663
        };

        // calculated using Direct Form II transposed
        const Buffer correctOutput_DF_II_transposed
        {
            0.993497481340776,
            -0.012920471820622,
            -0.012677533624121,
            -0.012366088337248,
            -0.011991422877808,
            -0.011559776288569,
            -0.011078167415518,
            -0.010554205846102,
            -0.009995893192319,
            -0.009411421918389,
            -0.008808978695558,
            -0.008196558742813,
            -0.007581796823572,
            -0.006971819569308,
            -0.006373122654555,
            -0.005791475121425,
            -0.005231851912892,
            -0.004698394485775,
            -0.004194398291940,
            -0.003722324984549
        };

        LookupTable table {impulse, InterpolationStrategy::linear};
        TabPlay inputTable {table, false};
        VariableHighpassFirstOrder filter {inputTable, cutoff};
        GraphManager graphManager {filter};
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

        auto out = graphManager.out();
        log.Record (areEqual (out, correctOutput_DF_II_transposed, threshold), message);
    }
    {
        const auto message = "VariableHighpassFirstOrder - PrepareToPlay called again, same parameters";

        const double sampleRate {48000};
        Constant cutoff {sampleRate/4.};

        const Buffer impulse {1,0,0,0};
        const int framesPerBuffer = impulse.size();

        const Buffer correctOutput {0.5, -0.5, 0, 0};

        LookupTable table {impulse, InterpolationStrategy::linear};
        TabPlay inputTable {table, false};
        VariableHighpassFirstOrder filter {inputTable, cutoff};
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
        const auto message = "VariableHighpassFirstOrder - PrepareToPlay called again with new sample rate, same buffer size";

        Constant cutoff {6543};

        const double sampleRate1 {48000};
        const double sampleRate2 {44100};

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
            0.686581862818002,
            -0.430374416934729,
            -0.160600120841786,
            -0.059930139430913,
            -0.022363754107925,
            -0.008345341802121,
            -0.003114178838585,
            -0.001162098577703,
            -0.000433653034812,
            -0.000161823582104,
            -0.000060386690794,
            -0.000022534122515,
            -0.000008408917112,
            -0.000003137902838,
            -0.000001170951514,
            -0.000000436956629,
            -0.000000163056364,
            -0.000000060846720,
            -0.000000022705789,
            -0.000000008472977
        };
        const Buffer correctOutput2
        {
            0.665299919967755,
            -0.445351872917307,
            -0.147233257901442,
            -0.048675291495400,
            -0.016092043577194,
            -0.005320027030855,
            -0.001758800084853,
            -0.000581459026531,
            -0.000192230261100,
            -0.000063551293551,
            -0.000021010047475,
            -0.000006945918332,
            -0.000002296319489,
            -0.000000759162855,
            -0.000000250979119,
            -0.000000082973656,
            -0.000000027431078,
            -0.000000009068710,
            -0.000000002998114,
            -0.000000000991176
        };

        LookupTable table {impulse, InterpolationStrategy::linear};
        TabPlay inputTable {table, false};
        VariableHighpassFirstOrder filter {inputTable, cutoff};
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
        const auto message = "VariableHighpassFirstOrder - PrepareToPlay called again with new buffer size, same sample rate";

        Constant cutoff {6543};

        const double sampleRate {44100};

        const Buffer impulse
        {
            1,0,0,0,0,
            0,0,0,0,0,
            0,0,0,0,0,
            0,0,0,0,0
        };
        const int framesPerBuffer1 = {17};
        const int framesPerBuffer2 = {9};

        const Buffer correctOutput1
        {
            0.665299919967755,
            -0.445351872917307,
            -0.147233257901442,
            -0.048675291495400,
            -0.016092043577194,
            -0.005320027030855,
            -0.001758800084853,
            -0.000581459026531,
            -0.000192230261100,
            -0.000063551293551,
            -0.000021010047475,
            -0.000006945918332,
            -0.000002296319489,
            -0.000000759162855,
            -0.000000250979119,
            -0.000000082973656,
            -0.000000027431078
        };
        const Buffer correctOutput2
        {
            0.665299919967755,
            -0.445351872917307,
            -0.147233257901442,
            -0.048675291495400,
            -0.016092043577194,
            -0.005320027030855,
            -0.001758800084853,
            -0.000581459026531,
            -0.000192230261100
        };

        LookupTable table {impulse, InterpolationStrategy::linear};
        TabPlay inputTable {table, false};
        VariableHighpassFirstOrder filter {inputTable, cutoff};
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
        const auto message = "VariableHighpassFirstOrder - full buffer, partial buffer";

        Constant cutoff {6943};
        const double sampleRate {48000};

        const Buffer impulse
        {
            1,0,0,0,0,
            0,0,0,0,0,
            0,0,0,0,0,
            0,0,0,0,0
        };
        const int fullBufferSize = 14;
        const int partialBufferSize = 6;

        const Buffer correctOutput1
        {
            0.671810036882913,
            -0.440962622452584,
            -0.151523608855129,
            -0.052066553652064,
            -0.017891113006655,
            -0.006147745571099,
            -0.002112488786635,
            -0.000725893552693,
            -0.000249431596122,
            -0.000085709703459,
            -0.000029451574625,
            -0.000010120152245,
            -0.000003477487461,
            -0.000001194934498
        };
        const Buffer correctOutput2
        {
            -0.000000410603480,
            -0.000000141091598,
            -0.000000048481905,
            -0.000000016659356,
            -0.000000005724489,
            -0.000000001967049
        };

        LookupTable table {impulse, InterpolationStrategy::linear};
        TabPlay inputTable {table, false};
        VariableHighpassFirstOrder filter {inputTable, cutoff};
        GraphManager graphManager {filter};
        graphManager.PrepareToPlay (sampleRate, fullBufferSize);

        auto out = graphManager.out();
        auto const & out2 = graphManager.out(1, partialBufferSize);

        log.Record (areEqual (out,  correctOutput1, threshold) &&
                    areEqual (out2, correctOutput2, partialBufferSize, threshold),
                    message);
    }
    {
        const auto message = "VariableHighpassFirstOrder - partial buffer, full buffer";

        Constant cutoff {6943};
        const double sampleRate {48000};

        const Buffer impulse
        {
            1,0,0,0,0,
            0,0,0,0,0,
            0,0,0,0,0,
            0,0,0,0,0
        };
        const int fullBufferSize = 14;
        const int partialBufferSize = 6;

        const Buffer correctOutput1
        {
            0.671810036882913,
            -0.440962622452584,
            -0.151523608855129,
            -0.052066553652064,
            -0.017891113006655,
            -0.006147745571099
        };
        const Buffer correctOutput2
        {
            -0.002112488786635,
            -0.000725893552693,
            -0.000249431596122,
            -0.000085709703459,
            -0.000029451574625,
            -0.000010120152245,
            -0.000003477487461,
            -0.000001194934498,
            -0.000000410603480,
            -0.000000141091598,
            -0.000000048481905,
            -0.000000016659356,
            -0.000000005724489,
            -0.000000001967049
        };

        LookupTable table {impulse, InterpolationStrategy::linear};
        TabPlay inputTable {table, false};
        VariableHighpassFirstOrder filter {inputTable, cutoff};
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
