// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef LST_BilinearTransformUtilities_hpp
#define LST_BilinearTransformUtilities_hpp

namespace lst
{

// warp discrete-time frequency (Hz) to continuous-time frequency (Hz) using the bilinear transform
double dt2ct (double f, double sampleRate);

// warp continuous-time frequency (Hz) to discrete-time frequency (Hz) using the bilinear transform
double ct2dt (double F, double sampleRate);

} // end namespace lst

#endif
