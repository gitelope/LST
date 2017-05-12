
#include "GraphManager.hpp"
#include <cassert>

void GraphManager::Schedule(SharedSource root)
{
    schedule.clear();
    alreadyVisited.clear();
    alreadyRanked.clear();
    assert(root!=nullptr);
    this->root = root;
    this->root->AddSelfToScheduleAndReturnRank(schedule,alreadyVisited,alreadyRanked);
}

void GraphManager::Render(long long currentTimeInSamples)
{
    for( auto & eachLayer : schedule )
        for ( auto eachNode : eachLayer )
        {
            assert(eachNode!=nullptr);
            eachNode->Render(currentTimeInSamples);
        }
}
std::vector<double> GraphManager::out() const
{
    assert(root!=nullptr);
    return root->out();
}
void GraphManager::PrepareToPlay(double frameRate, std::size_t framesPerBuffer)
{
    for( auto & eachLayer : schedule )
        for ( auto eachNode : eachLayer )
        {
            assert(eachNode!=nullptr);
            eachNode->PrepareToPlay(frameRate, framesPerBuffer);
        }
}
std::vector<Source *> GraphManager::children()
{
    assert(root!=nullptr);
    return {root.get()};
}
