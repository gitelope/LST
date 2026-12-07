// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef LST_wrapPhase_hpp
#define LST_wrapPhase_hpp

#include <cassert>
#include <cmath>

namespace lst
{

/// Returns phase wrapped into [0, 1).
inline double wrapPhase (double phase)
{
    if (phase >= 1 || phase < 0)
    {
        phase -= std::floor (phase);
        // Some tiny negative phases round up to exactly 1.
        if (phase == 1) phase = 0;
    }
    assert (phase >= 0 && phase < 1);
    return phase;
}

} // namespace lst
#endif

