// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef ButterworthUtilities_Tests_hpp
#define ButterworthUtilities_Tests_hpp

#include "../helper_functions.hpp"
#include <LST/filters/Butterworth/ButterworthUtilities.hpp>

void TestButterworthUtilities (TestLog & log, const double threshold)
{
    {
        const double fs {48000};
        
        const double f_edge {21387};
        const double a_edge {-2};
        
        const double f_stop {23826};
        const double a_stop {-77};
        
        const double correct_order {3.359032420788336};
        const double N = butter_LP_fractional_order (f_edge, a_edge, f_stop, a_stop, fs);

        log.Record (areEqual (N, correct_order, threshold), "ButterworthUtilities, butter_LP_fractional_order()");
    }
    {
        const double fs {48000};

        const double f_edge {21387};
        const double a_edge {-2};

        const double f_stop {23826};
        const double a_stop {-77};

        const int correct_order {4};
        const double N = butter_LP_order (f_edge, a_edge, f_stop, a_stop, fs);

        log.Record (areEqual (N, correct_order, threshold), "ButterworthUtilities, butter_LP_order()");
    }
    {
        const double fs {96000};

        const int N {7};
        const double f_stop {37678};
        const double a_stop {-90};

        const double correct_cutoff {17568.22835051058};
        const double fc = butter_LP_cutoff (N, f_stop, a_stop, fs);

        log.Record (areEqual (fc, correct_cutoff, threshold), "ButterworthUtilities, butter_LP_cutoff()");
    }
    {
        const double fs {44100};

        const int N {8};
        const double a_edge {-1.35};

        const double f_stop {1517};
        const double a_stop {-120};

        const double correct_edge {254.2410422408939};
        const double f_edge = butter_LP_bandedge_frequency (N, f_stop, a_edge, a_stop, fs);

        log.Record (areEqual (f_edge, correct_edge, threshold), "ButterworthUtilities, butter_LP_bandedge_frequency()");
    }
}

#endif
