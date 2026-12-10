// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef partial_block_and_prepare_checks_hpp
#define partial_block_and_prepare_checks_hpp

// Tests that compare two copies of the same graph, so a Source can be checked
// with partial blocks and with PrepareToPlay called again without working out
// its expected output by hand.
//
// Graph is a struct that builds the graph from its members, upstream first,
// and ends with a GraphManager named graphManager. Its constructor takes the
// number of samples the comparison will render, so an input such as a table
// can be made long enough; a Graph whose input has no length ignores it.
//
// Example:
//
//     struct DelayGraph
//     {
//         explicit DelayGraph (int length)
//         :table {ramp (length), InterpolationStrategy::linear}
//         {}
//
//         LookupTable table;
//         TabPlay input {table, false};
//         Delay delay {0.1, input, InterpolationStrategy::linear};
//         GraphManager graphManager {delay};
//     };
//
// Each comparison builds two Graphs, so the copies share nothing.

#include "helper_functions.hpp"
#include <LST/Buffer.hpp>
#include <LST/GraphManager.hpp>

#include <algorithm>
#include <numeric>
#include <vector>

// 1, 2, 3, … size: an input in which every sample differs, so a sample
// played early, late or twice changes the output.
inline Buffer ramp (int size)
{
    Buffer output (size);
    for (int i = 0; i < size; ++i)
        output[i] = i + 1;
    return output;
}

// Renders one block of each size in blockSizes, in order, and returns them
// joined together.
inline Buffer renderInBlocks (GraphManager & graphManager, std::vector<int> const & blockSizes)
{
    Buffer output;
    for (const int samplesRequested : blockSizes)
    {
        Buffer const & block {graphManager.out (1, samplesRequested)};
        for (int i = 0; i < samplesRequested; ++i)
            output.push_back (block[i]);
    }
    return output;
}

// Renders the given number of full blocks of framesPerBuffer samples.
inline Buffer renderFullBlocks (GraphManager & graphManager, int blocks, int framesPerBuffer)
{
    return renderInBlocks (graphManager, std::vector<int> (static_cast<std::size_t> (blocks), framesPerBuffer));
}

struct PartialBlockSettings
{
    std::vector<int> partialBlockSizes;
    int framesPerBuffer;
    double sampleRate;
};

// True when a graph rendered in blocks of the given partial sizes gives the
// same output as a copy rendered in full blocks. The full-block copy renders
// enough blocks to cover the partial ones, and only that many samples are
// compared.
template <typename Graph>
bool rendersSameInPartialBlocks (PartialBlockSettings const & pbs, double threshold)
{
    const int totalSamples {std::accumulate (pbs.partialBlockSizes.begin(), pbs.partialBlockSizes.end(), 0)};
    const int blocks {(totalSamples + pbs.framesPerBuffer - 1) / pbs.framesPerBuffer};

    Graph fullBlocks {blocks * pbs.framesPerBuffer};
    fullBlocks.graphManager.PrepareToPlay (pbs.sampleRate, pbs.framesPerBuffer);

    Graph partialBlocks {totalSamples};
    partialBlocks.graphManager.PrepareToPlay (pbs.sampleRate, pbs.framesPerBuffer);

    const Buffer fullBlockOutput {renderFullBlocks (fullBlocks.graphManager, blocks, pbs.framesPerBuffer)};
    const Buffer partialBlockOutput {renderInBlocks (partialBlocks.graphManager, pbs.partialBlockSizes)};

    return areEqual (fullBlockOutput, partialBlockOutput, totalSamples, threshold);
}

struct SampleRateAndBlockSizeChange
{
    double startingSampleRate;
    double newSampleRate;
    int startingFramesPerBuffer;
    int newFramesPerBuffer;
    int blocks;
};

// True when a graph that has rendered, then been prepared again with a new
// sample rate and block size, gives the same output as a copy prepared only
// with the new ones. That shows PrepareToPlay cleared the history and
// adapted to the new settings. Each render is c.blocks full blocks.
template <typename Graph>
bool rendersSameAfterChangingSampleRateAndBlockSize (SampleRateAndBlockSizeChange const & c,
                                                     double threshold)
{
    // The most samples either graph renders between two calls to PrepareToPlay.
    const int length {c.blocks * std::max (c.startingFramesPerBuffer, c.newFramesPerBuffer)};

    Graph preparedTwice {length};
    preparedTwice.graphManager.PrepareToPlay (c.startingSampleRate, c.startingFramesPerBuffer);
    renderFullBlocks (preparedTwice.graphManager, c.blocks, c.startingFramesPerBuffer);
    preparedTwice.graphManager.PrepareToPlay (c.newSampleRate, c.newFramesPerBuffer);

    Graph preparedOnce {length};
    preparedOnce.graphManager.PrepareToPlay (c.newSampleRate, c.newFramesPerBuffer);

    const Buffer preparedTwiceOutput {renderFullBlocks (preparedTwice.graphManager, c.blocks, c.newFramesPerBuffer)};
    const Buffer preparedOnceOutput {renderFullBlocks (preparedOnce.graphManager, c.blocks, c.newFramesPerBuffer)};

    return areEqual (preparedTwiceOutput, preparedOnceOutput, threshold);
}

struct SampleRateChange
{
    double startingSampleRate;
    double newSampleRate;
    int framesPerBuffer;
    int blocks;
};

// The same comparison, with only the sample rate changing.
template <typename Graph>
bool rendersSameAfterChangingSampleRate (SampleRateChange const & src, double threshold)
{
    return rendersSameAfterChangingSampleRateAndBlockSize<Graph>
    (
        {
            .startingSampleRate = src.startingSampleRate,
            .newSampleRate = src.newSampleRate,
            .startingFramesPerBuffer = src.framesPerBuffer,
            .newFramesPerBuffer = src.framesPerBuffer,
            .blocks = src.blocks
        },
        threshold
    );
}

struct BlockSizeChange
{
    int startingFramesPerBuffer;
    int newFramesPerBuffer;
    double sampleRate;
    int blocks;
};

// The same comparison, with only the block size changing.
template <typename Graph>
bool rendersSameAfterChangingBlockSize (BlockSizeChange const & bsc, double threshold)
{
    return rendersSameAfterChangingSampleRateAndBlockSize<Graph>
    (
        {
            .startingSampleRate = bsc.sampleRate,
            .newSampleRate = bsc.sampleRate,
            .startingFramesPerBuffer = bsc.startingFramesPerBuffer,
            .newFramesPerBuffer = bsc.newFramesPerBuffer,
            .blocks = bsc.blocks
        },
        threshold
    );
}

#endif
