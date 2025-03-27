
#ifndef VariableLowpass_Tests_hpp
#define VariableLowpass_Tests_hpp

#include <filters/VariableLowpass.hpp>
#include <math/Constant.hpp>
#include <GraphManager.hpp>
#include <sampling/LookupTable.hpp>
#include <sampling/table_lookup/TabPlay.hpp>
#include "../helper_functions.hpp"

void TestVariableLowpass (TestLog & log, const double threshold)
{
    {
        const auto message = "VariableLowpass - fixed cutoff, fc = fs/4";

        const double sampleRate {48000};
        Constant cutoff {sampleRate/4.};

        const Buffer impulse {1,0,0,0};
        const int framesPerBuffer = impulse.size();

        const Buffer correctOutput {0.5, 0.5, 0, 0};

        LookupTable table {impulse, InterpolationStrategy::linear};
        TabPlay inputTable {table, false};
        VariableLowpass filter {inputTable, cutoff};
        GraphManager graphManager {filter};
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

        auto out = graphManager.out();
        log.Record (areEqual (out, correctOutput, threshold), message);
    }
    {
        const auto message = "VariableLowpass - fixed cutoff";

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
        VariableLowpass filter {inputTable, cutoff};
        GraphManager graphManager {filter};
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

        auto out = graphManager.out();
        log.Record (areEqual (out, correctOutput, threshold), message);
    }
}
#endif
