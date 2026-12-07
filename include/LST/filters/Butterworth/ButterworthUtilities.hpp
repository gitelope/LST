// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef ButterworthUtilities_hpp
#define ButterworthUtilities_hpp

namespace lst
{

// discrete-time Butterworth LP filter order from
// band-edge frequency (Hz) and attenuation (dB),
// stopband frequency (Hz) and attenuation (dB),
// and sample rate.
//
// Fractional filter order, determined by bandedge and bandstop parameters,
// rounded up to the nearest integer.
int butter_LP_order (double f_edge, double a_edge,
                     double f_stop, double a_stop,
                     double fs);

// discrete-time Butterworth LP filter **fractional** order from
// band-edge frequency (Hz) and attenuation (dB),
// stopband frequency (Hz) and attenuation (dB),
// and sample rate.
//
// Fractional filter order given bandedge and bandstop parameters.
double butter_LP_fractional_order (double f_edge, double a_edge,
                                   double f_stop, double a_stop,
                                   double fs);

// discrete-time Butterworth LP filter cutoff frequency (Hz) from
// order,
// stopband frequency (Hz) and attenuation (dB),
// and sample rate
//
// Useful for calculating filter cutoff using bandstop parameters after
// order has been chosen.
double butter_LP_cutoff (int order, double f_stop, double a_stop, double fs);

// discrete-time Butterworth LP filter bandedge frequency from
// order,
// stopband frequency (Hz),
// bandedge and stopband attenuations (dB),
// and sample rate
//
// After calculating order from bandedge and stopband parameters
// and rounding order up to the nearest integer,
// tells you what (higher) bandedge frequency you have if you use that order
// with the all the other parameters used to calculate it except the original bandedge frequency.
// In this way, the original bandedge frequency can be thought of as a desired minimum and
// the newly calculated bandedge frequency as an improvement on that.
double butter_LP_bandedge_frequency (int order, double f_stop, double a_edge, double a_stop, double fs);

} // end namespace lst

#endif
