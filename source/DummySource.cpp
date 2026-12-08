// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include <LST/DummySource.hpp>
#include <stdexcept>

namespace lst
{

void DummySource::Render (long long /*currentTimeInSamples*/, int /*samplesRequested*/)
{ throw std::logic_error (errorMessage); }

void DummySource::PrepareToPlay (double /*frameRate*/, int /*framesPerBuffer*/)
{ throw std::logic_error (errorMessage); }

Buffer const & DummySource::out() const
{ throw std::logic_error (errorMessage); }

std::vector<Source *> const & DummySource::children()
{ throw std::logic_error (errorMessage); }

std::size_t DummySource::AddSelfToScheduleAndReturnRank (std::vector<std::vector<Source *>> & /*schedule*/,
                                                         std::unordered_set<Source *> & /*alreadyVisited*/,
                                                         std::unordered_map<Source *, std::size_t> & /*alreadyRanked*/)
{ throw std::logic_error (errorMessage); }


} // namespace lst
