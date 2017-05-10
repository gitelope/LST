
#include "Source.hpp"

// virtual destructor
Source::~Source(){}

SharedSource Source::getSharedPtr() // calling before a shared_ptr to this exists is UB. Watch out.
{
    return shared_from_this();
}

size_t Source::AddSelfToScheduleAndReturnRank(std::vector<std::vector<SharedSource>> & schedule, std::unordered_set<SharedSource> & alreadyVisited, std::unordered_map<SharedSource,size_t> & alreadyRanked)
{
    alreadyVisited.insert(this->getSharedPtr()); // prevent infinite looping through cycles
    auto listOfChildren = children();
    size_t rank = 0;
    if(listOfChildren.size() > 0)
    {
        for(auto child : listOfChildren)
        {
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
        
        schedule[rank].push_back(this->getSharedPtr());
        //std::pair<Source*,size_t> pair(&source,rank);
        alreadyRanked.insert({this->getSharedPtr(),rank});
        return rank;
}
