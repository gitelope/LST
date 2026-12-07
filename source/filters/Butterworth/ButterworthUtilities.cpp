// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include <LST/filters/Butterworth/ButterworthUtilities.hpp>
#include <LST/filters/BilinearTransformUtilities.hpp>
#include <cmath>

namespace lst
{

int butter_LP_order (double f_edge, double a_edge, double f_stop, double a_stop, double fs)
{
    return static_cast<int> (std::ceil (butter_LP_fractional_order (f_edge, a_edge, f_stop, a_stop, fs)));
}

double butter_LP_fractional_order (double f_edge, double a_edge, double f_stop, double a_stop, double fs)
{
    // pre-warp discrete-time frequencies using the bilinear transform
    const double F_edge {dt2ct (f_edge, fs)};
    const double F_stop {dt2ct (f_stop, fs)};

    return std::log (std::sqrt ((std::pow (10.,-a_stop/10) - 1) / (std::pow (10.,-a_edge/10) - 1))) / std::log (F_stop / F_edge);
}

double butter_LP_cutoff (int order, double f_stop, double a_stop, double fs)
{
    // pre-warp discrete-time stopband frequency using the bilinear transform
    const double F_stop {dt2ct (f_stop, fs)};

    // calculate continuous-time cutoff frequency
    const double Fc = F_stop / std::pow ((std::pow (10., -a_stop/10.) - 1.), 1. / (2.*order));

    // warp to discrete-time using the bilinear transform
    return ct2dt (Fc, fs);
}

double butter_LP_bandedge_frequency (int order, double f_stop, double a_edge, double a_stop, double fs)
{
    // pre-warp discrete-time stopband frequency using the bilinear transform
    const double F_stop {dt2ct (f_stop, fs)};

    // calculate continuous-time band-edge frequency
    const double F_edge = F_stop / std::pow (((std::pow (10., -a_stop/10.) - 1) / (std::pow (10., -a_edge/10.) - 1)), 1./(2.*order));

    // warp to discrete-time using the bilinear transform
    return ct2dt (F_edge, fs);
}

} // end namespace lst
