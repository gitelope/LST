
#include "GraphManager.hpp"
#include "Source.hpp"
#include <cassert>

namespace lst
{

GraphManager::GraphManager(Source & root)
:root(root)
,framesPerBuffer(0)
,currentTimeInSamples(0)
{}

std::vector<double> GraphManager::out()
{
    for( auto & eachLayer : schedule )
    {
        for ( auto eachNode : eachLayer )
        {
            assert(eachNode!=nullptr);
            eachNode->Render(currentTimeInSamples);
        }
    }
    currentTimeInSamples += framesPerBuffer;

    return root.out();
}


// GraphCycleException will be thrown if graph has a cycle in it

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