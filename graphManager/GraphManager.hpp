
#ifndef GraphManager_hpp
#define GraphManager_hpp

#include "Source.hpp"
#include <unordered_set>
#include <unordered_map>

/// Handles scheduling of rendering in nodes in the audio graph.

// Current strategy is to put all the leaves in a list (the first list within a list) and then put all the nodes that would be leaves if the current leaves were removed in the next list and so on until the last list is constructed, containing just the root.

// If rendering is single-threaded, then this is an easy way to make sure sources are rendered before their sinks. A renderer renders all the nodes in each (let's call it a) layer of leaves before moving to the next. Which order it renders the nodes within a given list is not important. The important thing is it triggers rendering in the initial layer of leaves and then the next and so on, until the root has rendered it's audio.

// Similarly, a concurrent approach could use the same schedule to render, but in some situations, significant time could be wasted as you'd have to wait for all the nodes to render before preceeding to the next list. This could be alleviated by checking to see if all the children of a candidate node in the next list had rendered. But how you'd do that without wasting time repeatedly checking (in case of failure) is unclear. It would be worth running some tests scenarios to see how much time would actually be wasted waiting.

class GraphManager : public Source {
    
public:
    void Schedule(SharedSource root); // call before rendering if the graph changes. (static graphs require just one call at the outset.)
    // Source interface
    void Render(long long currentTimeInSamples) override;
    std::vector<double> out() const override;
    void PrepareToPlay(double frameRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    // end Source interface
private:
    size_t AddSelfToScheduleAndReturnRank(Source & source);

    SharedSource root; // participate in ownership of root. (would unique be better?)
    std::vector<std::vector<Source *>> schedule;
    std::unordered_set<Source *> alreadyVisited; // to avoid endless looping when traversing the graph
    std::unordered_map<Source *,size_t> alreadyRanked; // don't consider nodes which have already been added to the schedule.
    
};

#endif
