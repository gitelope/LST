
#include "GraphManager.hpp"
#include "Source.hpp"
#include <cassert>
#include <iostream>
#include <string>
#include <future>

namespace lst
{

GraphManager::GraphManager (Source & root)
:root (root)
{}

std::vector<double> GraphManager::out (unsigned concurrentTasks)
{
    assert (framesPerBuffer > 0);
    return out (concurrentTasks, framesPerBuffer);
}

std::vector<double> GraphManager::out (unsigned concurrentTasks, size_t samplesRequested)
{
    assert (concurrentTasks >= 1);
    assert (samplesRequested > 0);

    for (auto & eachLayer : schedule)
    {
        if (concurrentTasks > 1)
        {
            // adapted from
            // https://medium.com/@phostershop/solving-multithreaded-raytracing-issues-with-c-11-7f018ecd76fa#.67oincayf

            const std::size_t N (eachLayer.size());
            std::size_t tasks = concurrentTasks;
            volatile std::atomic<std::size_t> count(0);
            std::vector<std::future<void>> futures;

            auto Render = [N, &count, &eachLayer, samplesRequested, this]()
            {
                while (true)
                {
                    std::size_t index = count++;
                    if (index >= N) break;
                    if(eachLayer[index] != nullptr) // perhaps an assertion would be better.
                    {
                        eachLayer[index]->Render (currentTimeInSamples, samplesRequested);
                    }
                }
            };

            while (tasks--)
            {
                futures.emplace_back (std::async (Render));

            }
        }
        else
        {
            for (auto eachNode : eachLayer)
            {
                assert(eachNode!=nullptr);
                eachNode->Render (currentTimeInSamples, samplesRequested);
            }
        }
    }
    currentTimeInSamples += samplesRequested;

    return root.out();
}

void GraphManager::PrepareToPlay (double frameRate, std::size_t framesPerBuffer_)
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
