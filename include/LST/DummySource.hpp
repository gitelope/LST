// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef LST_DummySource_hpp
#define LST_DummySource_hpp

#include <LST/Source.hpp>

namespace lst
{

    /// To be used as a place holder for setting up a dummy input at construction time in a feedback scenario. If user does not replace with a 'legit' input, exception will be thrown when methods of the Source interface are called.

class DummySource : public lst::Source
{

public:

    // Source
    void Render (long long currentTimeInSamples, int samplesRequested) override;
    void PrepareToPlay (double frameRate, int framesPerBuffer) override;
    Buffer const & out() const override;
    std::vector<Source *> const & children() override;
    std::size_t AddSelfToScheduleAndReturnRank (std::vector<std::vector<Source *>> & schedule,
                                                std::unordered_set<Source *> & alreadyVisited,
                                                std::unordered_map<Source *, std::size_t> & alreadyRanked) override;
    // end Source

private:

    static constexpr const char * errorMessage = "DummySource should have been replaced with a real source.";
};


} // namespace lst

#endif
