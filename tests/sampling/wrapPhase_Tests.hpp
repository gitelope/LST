// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef wrapPhase_Tests_hpp
#define wrapPhase_Tests_hpp

#include "../helper_functions.hpp"
#include <LST/sampling/table_lookup/wrapPhase.hpp>
#include <cmath>

// Run with a threshold of 0.

void TestWrapPhase (TestLog & log, const double threshold)
{
    const double justBelowOne  {std::nextafter (1., 0.)};
    const double justAboveZero {std::nextafter (0., 1.)};

    // phase already in [0, 1): returned as is
    log.Record (areEqual (wrapPhase (0.), 0., threshold) &&
                areEqual (wrapPhase (justAboveZero), justAboveZero, threshold) &&
                areEqual (wrapPhase (0.25), 0.25, threshold) &&
                areEqual (wrapPhase (justBelowOne), justBelowOne, threshold),
                "wrapPhase - phase in [0, 1) is unchanged");

    // phase >= 1: wraps down into [0, 1)
    log.Record (areEqual (wrapPhase (1.), 0., threshold) &&
                areEqual (wrapPhase (1.25), 0.25, threshold) &&
                areEqual (wrapPhase (3.25), 0.25, threshold),
                "wrapPhase - phase of 1 or more wraps down");

    // phase < 0: wraps up into [0, 1)
    log.Record (areEqual (wrapPhase (-0.25), 0.75, threshold) &&
                areEqual (wrapPhase (-1.), 0., threshold) &&
                areEqual (wrapPhase (-2.75), 0.25, threshold),
                "wrapPhase - negative phase wraps up");

    // proper handling of rounding edge case:
    // For a negative phase p, p - floor (p) = p + 1. When p is above about -5.55e-17 (-2^-54),
    // p + 1 is closer to 1 than to justBelowOne and rounds to exactly 1, outside [0, 1).
    // -1e-17 is in that range and must come back as 0.
    // -6e-17 is just outside it: p + 1 rounds to justBelowOne, which is already valid.
    log.Record (areEqual (wrapPhase (-1e-17), 0., threshold) &&
                areEqual (wrapPhase (-6e-17), justBelowOne, threshold),
                "wrapPhase - tiny negative phase stays below 1 despite intermediate rounding");
}

#endif
