// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef LST_GraphManager_hpp
#define LST_GraphManager_hpp

#include <LST/Buffer.hpp>
#include <LST/Source.hpp>
#include <unordered_map>
#include <unordered_set>
#include <vector>

/// Handles scheduling of rendering in nodes in the audio graph.

// Current strategy is to put all the leaves in a list (the first list within a list) and then put all the nodes that would be leaves if the current leaves were removed in the next list and so on until the last list is constructed, containing just the root.

// If rendering is single-threaded, then this is an easy way to make sure sources are rendered before their sinks. A renderer renders all the nodes in each (let's call it a) layer of leaves before moving to the next. Which order it renders the nodes within a given list is not important. The important thing is it triggers rendering in the initial layer of leaves and then the next and so on, until the root has rendered its audio.

// Similarly, a concurrent approach could use the same schedule to render, but in some situations, significant time could be wasted as you'd have to wait for all the nodes to render before preceeding to the next list. This could be alleviated by checking to see if all the children of a candidate node in the next list had rendered. But how you'd do that without wasting time repeatedly checking (in case of failure) is unclear. It would be worth running some tests scenarios to see how much time would actually be wasted waiting.

namespace lst
{

class GraphManager
{

public:

    GraphManager (Source & root);
    void PrepareToPlay (double frameRate, int framesPerBuffer);

    // concurrentTasks will be the maximum number of concurrent tasks spawned unless
    // a Source spawns some more.
    //
    // Method might be best for use with offline rendering due to the
    // potentially slow startup cost with std::async.
    //
    // Current version of Tracey uses this method, supplying the number of tasks.
    // Demos and examples also use this with default value.
    Buffer const & out (int concurrentTasks = 1);

    // This was created b/c Reaper was supplying buffers of a sample size smaller
    // than block size near loop points, causing a crash when my JUCE plug-in was in use.
    Buffer const & out (int concurrentTasks, int samplesRequested);

    // More commonly reffered to as the "sample rate" though frame rate is more accurate
    // since the number of samples per unit time is the product of frame rate and the
    // number of channels.
    double frameRate () const;

    int framesPerBuffer () const;

private:

    Source & root;

    std::vector<std::vector<Source *>> schedule;
    std::unordered_set<Source *> alreadyVisited; // to avoid endless looping when traversing the graph
    std::unordered_map<Source *, std::size_t> alreadyRanked; // don't consider nodes which have already been added to the schedule.

    int framesPerBuffer_ {0};
    double frameRate_ {0};
    long long currentTimeInSamples {0};
};

} // namespace lst

#endif
