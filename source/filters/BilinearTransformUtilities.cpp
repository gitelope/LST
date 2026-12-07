// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include <LST/filters/BilinearTransformUtilities.hpp>
#include <LST/math/constants.hpp>
#include <cmath>

namespace lst
{

double dt2ct (double f, double sampleRate)
{
    return sampleRate / pi * std::tan (pi * f / sampleRate);
}

double ct2dt (double F, double sampleRate)
{
    return sampleRate / pi * std::atan (pi * F / sampleRate);
}

} // end namespace lst
