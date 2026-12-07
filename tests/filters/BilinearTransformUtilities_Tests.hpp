// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef BilinearTransformUtilities_Tests_hpp
#define BilinearTransformUtilities_Tests_hpp

#include "../helper_functions.hpp"
#include <LST/filters/BilinearTransformUtilities.hpp>

void TestBilinearTransformUtilities (TestLog & log, const double threshold)
{
    {
        // dt2ct
        const double f {12345.};
        const double fs {48000.};
        const double F = dt2ct (f, fs);
        log.Record (areEqual (F, 15984.93758272846, threshold), "BilinearTransfromUtilities: dt2ct()");
    }
    {
        // ct2dt
        const double F {13579.};
        const double fs {96000.};
        const double f = ct2dt (F, fs);

        log.Record (areEqual (f, 12778.13874340984, threshold), "BilinearTransfromUtilities: ct2dt()");
    }
}

#endif
