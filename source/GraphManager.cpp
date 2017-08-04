
#include "GraphManager.hpp"
#include <cassert>

GraphManager::GraphManager(Source * root)
:framesPerBuffer(0),
currentTimeInSamples(0)
{
    assert(root!=nullptr);
    this->root = root;
}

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

    assert(root!=nullptr);
    return root->out();
}
void GraphManager::PrepareToPlay(double frameRate, std::size_t framesPerBuffer) // GraphCycleException will be thrown if graph has a cycle in it
{
    // create render schedule
    this->root->AddSelfToScheduleAndReturnRank(schedule,alreadyVisited,alreadyRanked);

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
