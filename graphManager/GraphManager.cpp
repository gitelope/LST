
#include "GraphManager.hpp"
#include <cassert>

void GraphManager::Schedule(SharedSource root)
{
    assert(root!=nullptr);
    this->root = root;
    AddSelfToScheduleAndReturnRank(*root);
}

size_t GraphManager::AddSelfToScheduleAndReturnRank(Source & source)
{
    alreadyVisited.insert(&source); // prevent infinite looping through cycles
    auto listOfChildren = source.children();
    size_t rank = 0;
    if(listOfChildren.size() > 0)
    {
        for(auto child : listOfChildren)
        {
            if(alreadyVisited.find(child) == alreadyVisited.end()) // if not already visited
            {
                const auto childsRank = AddSelfToScheduleAndReturnRank(*child);
                if ( childsRank+1 > rank ) rank = childsRank+1;
            }
            else // child has been visited
            {
                // if visited child already ranked,
                auto search = alreadyRanked.find(child);
                if(search != alreadyRanked.end())
                {
                    const auto childsRank = search->second;
                    if ( childsRank+1 > rank ) rank = childsRank+1;
                }
            }
        }
    }
    if(schedule.size() < rank + 1) schedule.push_back({});
    assert(schedule.size() >= rank+1);
    
    schedule[rank].push_back(&source);
    //std::pair<Source*,size_t> pair(&source,rank);
    alreadyRanked.insert({&source,rank});
    return rank;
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
