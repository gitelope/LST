
#include "Source.hpp"
// ** Consider replacing the one assertion with an exception. **
#include <cassert>

namespace lst
{

// virtual destructor
Source::~Source(){}

size_t Source::AddSelfToScheduleAndReturnRank(std::vector<std::vector<Source *>> & schedule, std::unordered_set<Source *> & alreadyVisited, std::unordered_map<Source *,size_t> & alreadyRanked)
{
    alreadyVisited.insert(this);
    size_t rank = 0;

    auto listOfChildren = children();
    if(listOfChildren.size() > 0)
    {
        for(auto child : listOfChildren)
        {
            if(alreadyVisited.find(child) == alreadyVisited.end()) // if not already visited
            {
                const auto childsRank = child->AddSelfToScheduleAndReturnRank(schedule,alreadyVisited,alreadyRanked);

                // rank should be one higher than the highest ranked child
                if ( childsRank+1 > rank ) rank = childsRank+1;
            }
            else // child has been visited
            {
                // already visited implies already ranked (since there are no cycles)
                auto searchResult = alreadyRanked.find(child);
                // assert(searchResult != alreadyRanked.end()); // catch cycle when debugging
                if(searchResult == alreadyRanked.end()) throw GraphCycleException();
                
                // rank should be one higher than the highest ranked child
                const auto childsRank = searchResult->second;
                if ( childsRank+1 > rank ) rank = childsRank+1;
            }
        }
    }

    // add new row the the schedule if needed
    if(schedule.size() < rank + 1) schedule.push_back({}); 
    assert(schedule.size() >= rank+1); // ** Consider replacing the assertion with an exception. **

    // add self to schedule
    schedule[rank].emplace_back(this);

    // record rank
    alreadyRanked.insert({this,rank}); // std::pair<Source*,size_t>

    return rank;
}
    
} // namespace lst
