
#include "GraphManager.hpp"
#include <cassert>

GraphManager::GraphManager(SharedSource root)
:framesPerBuffer(0),
currentTimeInSamples(0)
{
    assert(root!=nullptr);
    this->root = root;
    this->root->AddSelfToScheduleAndReturnRank(schedule,alreadyVisited,alreadyRanked);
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
void GraphManager::PrepareToPlay(double frameRate, std::size_t framesPerBuffer)
{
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
