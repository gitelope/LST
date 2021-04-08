
#include "GraphManager.hpp"
#include "Source.hpp"
#include <cassert>
#include <iostream>
#include <string>
#include <future>

namespace lst
{

GraphManager::GraphManager(Source & root)
:root(root)
,framesPerBuffer(0)
,currentTimeInSamples(0)
{}

std::vector<double> GraphManager::out(unsigned concurrentTasks)
{
    for( auto & eachLayer : schedule )
    {
		if (concurrentTasks > 1)
		{
			// adapted from
			// https://medium.com/@phostershop/solving-multithreaded-raytracing-issues-with-c-11-7f018ecd76fa#.67oincayf
			
			const std::size_t N (eachLayer.size());
			std::size_t tasks = concurrentTasks;
			volatile std::atomic<std::size_t> count(0);
			std::vector<std::future<void>> futures;
			
			auto Render = [N, &count, &eachLayer, this](size_t uniqueTaskNumber)
			{
				while (true)
				{
					std::size_t index = count++;
					if (index >= N) break;
					if(eachLayer[index] != nullptr) // perhaps an assertion would be better.
					{
						eachLayer[index]->Render(currentTimeInSamples, uniqueTaskNumber);
					}
				}
			};
			
			while (tasks--)
			{
				futures.emplace_back( std::async(Render, tasks) );
				
			}
		}
		else
		{
			for ( auto eachNode : eachLayer )
			{
				assert(eachNode!=nullptr);
				eachNode->Render(currentTimeInSamples, 0);
			}
		}
    }
    currentTimeInSamples += framesPerBuffer;

    return root.out();
}

void GraphManager::PrepareToPlay(double frameRate, std::size_t framesPerBuffer)
{
    // create render schedule
    root.AddSelfToScheduleAndReturnRank(schedule,alreadyVisited,alreadyRanked);

    this->framesPerBuffer = framesPerBuffer;
    for( auto & eachLayer : schedule )
    {
        for ( auto eachNode : eachLayer )
        {
            assert(eachNode!=nullptr);
            eachNode->PrepareToPlay(frameRate, this->framesPerBuffer);
        }
    }
}

} // namespace lst
