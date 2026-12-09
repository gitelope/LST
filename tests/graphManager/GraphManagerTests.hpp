// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef GraphManagerTests_hpp
#define GraphManagerTests_hpp

#include "../helper_functions.hpp"
#include <LST/DummySource.hpp>
#include <LST/GraphManager.hpp>
#include <LST/delay/Delay.hpp>
#include <LST/math/Add.hpp>
#include <LST/math/Mixer.hpp>
#include <LST/math/SquareRoot.hpp>
#include <LST/sampling/GenerateTable.hpp>
#include <LST/sampling/LookupTable.hpp>
#include <LST/sampling/table_lookup/LookupOscillator.hpp>
#include <cmath>
#include <list>

void RunTest_ParentAnd2Children (TestLog &, double threshold); // downmix
void RunTest_UpmixDownmix (TestLog &, double threshold); // upmix, then downmix
//void RunTest_DiamondWithCycle (TestLog &, double threshold);
void RunTest_Cycle (TestLog &, double threshold);
void RunTest_ConcurrentRendering (TestLog &, double threshold);

// use random doubles?

void TestGraphManager (TestLog & log)
{
    RunTest_ParentAnd2Children (log, 0);
    RunTest_UpmixDownmix (log, 0);
    //RunTest_DiamondWithCycle (log, 1e-13);
    RunTest_Cycle (log, 0);
    RunTest_ConcurrentRendering (log, 0);
}

void RunTest_ParentAnd2Children (TestLog & log, const double threshold)
{

    //[a+b]
    //  ^
    //  |
    //  +
    // ^ ^
    // | |
    // a b

    // why not just use random doubles?
    const double a = 6;
    const double b = 8;
    const double c = a+b;

    const double sampleRate = 48000;
    const int framesPerBuffer = 4;

    const Buffer correctOutput (framesPerBuffer, c);

    Constant A(a);
    Constant B(b);
    Add sum(A,B);

    GraphManager graphManager(sum);
    graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

    log.Record(areEqual(graphManager.out(),correctOutput,threshold), "GraphManager - 1 parent, 2 children");
}


void RunTest_UpmixDownmix (TestLog & log, const double threshold)
{
    // [2*sqrt(a)]
    //      ^
    //      |
    //      +
    //  ^       ^
    //  |       |
    // sqrt   sqrt
    //      ^
    //      |
    //      a
    constexpr double a = 9;
    const double correctAnswer = 2 * std::sqrt (a);
    constexpr int buffers = 3;
    constexpr int framesPerBuffer = 5;
    constexpr double sampleRate = 48000;

    const Buffer correctOutput (framesPerBuffer*buffers, correctAnswer);

    Constant constant(a);
    SquareRoot sqrt1(constant);
    SquareRoot sqrt2(constant);
    Add sum(sqrt1,sqrt2);

    GraphManager graphManager(sum);
    graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

    auto output = graphManager.out();
    int i = buffers;
    while(--i)
    {
        auto const & newOutput = graphManager.out();
        output.append (newOutput);
    }

    log.Record (areEqual (output, correctOutput, threshold), "GraphManager - upmix plus downmix (diamond)");
}

void RunTest_Cycle (TestLog & log, const double threshold)
{
    //  ^
    //  |
    //  *2
    // ^  |
    // |  v
    //  +
    //  ^
    //  |
    //  1
    //

    const double sampleRate = 48000;
    const int framesPerBuffer = 4;

    Constant one {1};
    // Since one input is feedback, it hasn't been constructed yet,
    // so just passing in the available input and a DummySource to
    // be replaced later:
    DummySource dummySource;
    Add add {one, dummySource};

    Gain times2 {2.,add};
    // Second input is now available:
    add.SetSecondInput (times2);

    GraphManager graphManager {times2};
    graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

    const Buffer correctOutput {2,2,2,2, 6,6,6,6, 14,14,14,14};

    auto output = graphManager.out();
    int buffers = 3;
    while(--buffers)
    {
        auto const & newOutput = graphManager.out();
        output.append (newOutput);
    }

    log.Record (areEqual (output, correctOutput, threshold), "GraphManager - simple cycle");
}

// Rendering with several tasks must give the same output as rendering with one,
// including a partial block and the full block after it.
void RunTest_ConcurrentRendering (TestLog & log, const double threshold)
{
    // Oscillators added in pairs, mixed and then delayed. Each of the first two
    // layers of the schedule holds several nodes, so out (concurrentTasks) can
    // render several of them at the same time.
    //
    //  osc 110  osc 220  osc 330  osc 440  osc 550  osc 660  osc 770  osc 880   layer 0
    //      \      /          \      /          \      /          \      /
    //        Add               Add               Add               Add          layer 1
    //         \                  \                /                /
    //          +------------------+-------+------+----------------+
    //                                     |
    //                                     v
    //                              Mixer (gain 1/8)                             layer 2
    //                                     |
    //                                     v
    //                               Delay (1 ms)                                layer 3

    constexpr int pairs = 4;

    struct AudioGraph
    {
        LookupTable table {4096, InterpolationStrategy::hermite};
        std::list<LookupOscillator> oscillators;
        std::list<Add> sums;
        Mixer mixer {1.0 / (2 * pairs)};
        Delay delay {0.001, mixer, InterpolationStrategy::linear};

        AudioGraph()
        {
            GenerateWavetable (WaveShape::SINE, table);
            for (int i = 0; i < pairs; ++i)
            {
                auto & first = oscillators.emplace_back (1.0, 110.0 * (2 * i + 1), table);
                auto & second = oscillators.emplace_back (1.0, 110.0 * (2 * i + 2), table);
                mixer.AddSource (sums.emplace_back (first, second), 1.0);
            }
        }
    };

    constexpr int concurrentTasks {4};
    constexpr double sampleRate {48000};
    constexpr int framesPerBuffer {64};
    constexpr int partialBlockSize {20};
    constexpr int fullBlocks {4};

    AudioGraph serialGraph;
    AudioGraph concurrentGraph;

    GraphManager serial {serialGraph.delay};
    GraphManager concurrent {concurrentGraph.delay};
    serial.PrepareToPlay (sampleRate, framesPerBuffer);
    concurrent.PrepareToPlay (sampleRate, framesPerBuffer);

    Buffer serialOutput;
    Buffer concurrentOutput;
    for (int i = 0; i < fullBlocks; ++i)
    {
        serialOutput.append (serial.out (1));
        concurrentOutput.append (concurrent.out (concurrentTasks));
    }
    log.Record (areEqual (serialOutput, concurrentOutput, threshold),
                "GraphManager - concurrent rendering, full blocks");

    log.Record (areEqual (serial.out (1, partialBlockSize),
                          concurrent.out (concurrentTasks, partialBlockSize),
                          partialBlockSize, threshold),
                "GraphManager - concurrent rendering, partial block");

    log.Record (areEqual (serial.out (1), concurrent.out (concurrentTasks), threshold),
                "GraphManager - concurrent rendering, full block after a partial one");
}

#endif
