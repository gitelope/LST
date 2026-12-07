// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef ConvolverDirect_Tests_hpp
#define ConvolverDirect_Tests_hpp

#include "../helper_functions.hpp"
#include <LST/GraphManager.hpp>
#include <LST/convolution/ConvolverDirect.hpp>
#include <LST/sampling/LookupTable.hpp>
#include <LST/sampling/table_lookup/TabPlay.hpp>

void TestConvolverDirect (TestLog & log, const double threshold)
{
    {
        // test with impulse (the identity for convolution)

        const double sampleRate = 1; //samples per second
        const int framesPerBuffer = 4;

        Buffer impulseResponse {1};

        Buffer input {1,2,3,4};
        LookupTable table (input, InterpolationStrategy::linear);
        TabPlay inputTable(table,false);
        ConvolverDirect convolver (impulseResponse, inputTable);

        const Buffer correctOutput {1,2,3,4,  0,0,0,0};

        GraphManager graphManager(convolver);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        auto output = graphManager.out(); // input table
        auto const & output2 = graphManager.out(); // silence after table
        output.append (output2);

        log.Record (areEqual (output, correctOutput, threshold),"ConvolverDirect - original signal (convolved with impulse)");
    }
    {
        // test overlap/add with extra.size() < input.size()
        // impulseResponse.size() < input.size() + 1
        // m > n - 1

        const double sampleRate = 1; //samples per second
        const int framesPerBuffer = 4;

        const Buffer impulseResponse {1,1,1,1};

        const Buffer input {1,2,3,4};
        LookupTable table(input,InterpolationStrategy::linear);
        TabPlay inputTable(table,false);
        ConvolverDirect convolver(impulseResponse, inputTable);

        GraphManager graphManager(convolver);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        const Buffer correctOutput {1,3,6,10,  9,7,4,0};

        auto output = graphManager.out();
        auto const & output2 = graphManager.out();
        output.append (output2);

        log.Record(areEqual(output, correctOutput, threshold),"ConvolverDirect - m > n - 1");
    }
    {
        // test overlap/add with extra.size() == input.size()
        // impulseResponse.size() == input.size() + 1
        // m == n - 1

        const double sampleRate = 1; //samples per second
        const int framesPerBuffer = 4;

        const Buffer impulseResponse {1,1,1,1,1};

        const Buffer input {1,2,3,4};
        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay inputTable(table,false);

        ConvolverDirect convolver(impulseResponse, inputTable);

        GraphManager graphManager(convolver);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        const Buffer correctOutput {1,3,6,10, 10,9,7,4,  0,0,0,0};

        int buffers = 3;
        auto output = graphManager.out();
        while(--buffers)
        {
            auto const & newOutput = graphManager.out();
            output.append (newOutput);
        }

        log.Record(areEqual(output, correctOutput, threshold),"ConvolverDirect - m = n - 1");
    }
    {
        // test overlap/add with extra.size() > input.size()
        // impulseResponse.size() > input.size() + 1
        // m < n - 1

        const double sampleRate = 1; //samples per second
        const Buffer input {1,2,3,4};
        const int framesPerBuffer = input.size();

        const Buffer impulseResponse {1,1,1,1,1,1};

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay inputTable(table,false);

        ConvolverDirect convolver (impulseResponse, inputTable);

        GraphManager graphManager(convolver);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        const Buffer correctOutput {1,3,6,10,  10,10,9,7,  4,0,0,0};

        int buffers = 3;
        auto output = graphManager.out();
        while(--buffers)
        {
            auto const & newOutput = graphManager.out();
            output.append (newOutput);
        }

        log.Record(areEqual(output, correctOutput, threshold),"ConvolverDirect - m < n - 1");
    }
}

#endif
