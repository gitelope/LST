// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include <LST/Source.hpp>
// ** Consider replacing the one assertion with an exception. **
#include <cassert>

namespace lst
{

// virtual destructor
Source::~Source() = default;

std::size_t Source::AddSelfToScheduleAndReturnRank (std::vector<std::vector<Source *>> & schedule,
                                                    std::unordered_set<Source *> & alreadyVisited,
                                                    std::unordered_map<Source *, std::size_t> & alreadyRanked)
{
    alreadyVisited.insert(this); // prevent infinite looping through cycles
    auto listOfChildren = children();
    std::size_t rank = 0;
    if(listOfChildren.size() > 0)
    {
        for(auto child : listOfChildren)
        {
            assert(child);
            if(alreadyVisited.find(child) == alreadyVisited.end()) // if not already visited
            {
                const auto childsRank = child->AddSelfToScheduleAndReturnRank(schedule,alreadyVisited,alreadyRanked);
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

    schedule[rank].push_back(this);
    //std::pair<Source*,std::size_t> pair(&source,rank);
    alreadyRanked.insert({this,rank});
    return rank;
}

} // namespace lst
