
#include "GraphManager.hpp"
#include "Source.hpp"
#include <cassert>
#include <iostream>
#include <future>

namespace lst
{

GraphManager::GraphManager (Source & root)
:root (root)
{}

Buffer const & GraphManager::out (int concurrentTasks)
{
    assert (framesPerBuffer > 0);
    return out (concurrentTasks, framesPerBuffer);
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

void GraphManager::PrepareToPlay (double frameRate, int framesPerBuffer_)
{
    schedule.clear();
    alreadyVisited.clear();
    alreadyRanked.clear();

    // create render schedule
    root.AddSelfToScheduleAndReturnRank (schedule, alreadyVisited, alreadyRanked);

    framesPerBuffer = framesPerBuffer_;
    for (auto & eachLayer : schedule )
    {
        for (auto eachNode : eachLayer )
        {
            assert (eachNode!=nullptr);
            eachNode->PrepareToPlay (frameRate, framesPerBuffer);
        }
    }

    currentTimeInSamples = 0;
}

} // namespace lst
