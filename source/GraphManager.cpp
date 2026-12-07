// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include <LST/GraphManager.hpp>
#include <LST/Source.hpp>
#include <atomic>
#include <cassert>
#include <future>
#include <iostream>

namespace lst
{

GraphManager::GraphManager (Source & root_)
:root (root_)
{}

Buffer const & GraphManager::out (int concurrentTasks)
{
    assert (framesPerBuffer_ > 0);
    return out (concurrentTasks, framesPerBuffer_);
}

Buffer const & GraphManager::out (int concurrentTasks, int samplesRequested)
{
    assert (concurrentTasks >= 1);
    assert (samplesRequested > 0);

    if (concurrentTasks > 1)
    {
        for (auto & currentLayer : schedule)
        {
            std::atomic<std::size_t> nextIndex{0};
            const std::size_t layerSize {currentLayer.size()};

            std::vector<std::future<void>> futures;

            auto Render = [layerSize, &nextIndex, &currentLayer, samplesRequested, this]()
            {
                while (true)
                {
                    const std::size_t index {nextIndex++};
                    if (index >= layerSize) break;
                    assert (currentLayer[index]);
                    currentLayer[index]->Render (currentTimeInSamples, samplesRequested);
                }
            };

            for (int i=0; i<concurrentTasks; ++i)
            {
                futures.emplace_back (std::async (Render));
            }
        }
    }
    else
    {
        for (auto & currentLayer : schedule)
        {
            for (auto eachNode : currentLayer)
            {
                assert(eachNode);
                eachNode->Render (currentTimeInSamples, samplesRequested);
            }
        }
    }

    currentTimeInSamples += samplesRequested;

    return root.out();
}

void GraphManager::PrepareToPlay (double frameRate, int framesPerBuffer)
{
    assert (frameRate > 0 && "GraphManager::PrepareToPlay: frameRate must be positive.");
    assert (framesPerBuffer > 0 && "GraphManager::PrepareToPlay: framesPerBuffer must be positive.");

    schedule.clear();
    alreadyVisited.clear();
    alreadyRanked.clear();

    // create render schedule
    root.AddSelfToScheduleAndReturnRank (schedule, alreadyVisited, alreadyRanked);

    framesPerBuffer_ = framesPerBuffer;
    frameRate_ = frameRate;
    for (auto & eachLayer : schedule )
    {
        for (auto eachNode : eachLayer )
        {
            assert (eachNode!=nullptr);
            eachNode->PrepareToPlay (frameRate_, framesPerBuffer_);
        }
    }

    currentTimeInSamples = 0;
}

int GraphManager::framesPerBuffer () const
{
    return framesPerBuffer_;
}

double GraphManager::frameRate () const
{
    return frameRate_;
}

} // namespace lst
