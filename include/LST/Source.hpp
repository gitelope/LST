// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef LST_Source_hpp
#define LST_Source_hpp

#include <LST/Buffer.hpp>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace lst
{

/// Abstract base class for audio graph nodes.

class Source
{

public:

    Source() = default;
    // Copying and moving are not allowed, since Sources are connected via
    // references and pointers. (Declaring these stops the compiler from
    // generating move operations.) This also prevents slicing.
    Source (Source const &) = delete;
    Source & operator= (Source const &) = delete;
    virtual ~Source();

    virtual void Render (long long currentTimeInSamples, int samplesRequested) = 0;

    // PrepareToPlay should
    // 1. zero-out history (think IIR filters, delay lines, etc.)
    // 2. set buffer size and resize output buffers if necessary
    // 3. set sample rate (if appropriate)
    virtual void PrepareToPlay (double frameRate, int framesPerBuffer) = 0;

    virtual Buffer const & out() const = 0;

    virtual std::vector<Source *> const & children() = 0;

    // Defined, but can be overriden.
    // Used for automated render scheduling by GraphManager.
    virtual std::size_t AddSelfToScheduleAndReturnRank (std::vector<std::vector<Source *>> & schedule,
                                                        std::unordered_set<Source *> & alreadyVisited,
                                                        std::unordered_map<Source *, std::size_t> & alreadyRanked);
};

} // namespace lst

#endif
