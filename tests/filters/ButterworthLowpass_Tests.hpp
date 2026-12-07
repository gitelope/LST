// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef ButterworthLowpass_Tests_hpp
#define ButterworthLowpass_Tests_hpp

#include "../helper_functions.hpp"
#include <LST/GraphManager.hpp>
#include <LST/filters/Butterworth/ButterworthLowpass.hpp>
#include <LST/math/Constant.hpp>
#include <LST/sampling/LookupTable.hpp>
#include <LST/sampling/table_lookup/TabPlay.hpp>

void TestButterworthLowpass (TestLog & log, const double threshold)
{
    {
        // impulse response: first order, half Nyquist
        const int order {1};
        const double sampleRate {48000};
        const double cutoff {sampleRate / 2 / 2};

        // x(n)
        const Buffer in {1, 0, 0, 0};
        LookupTable table {in, InterpolationStrategy::linear};
        TabPlay inputTable {table, false};
        ButterworthLowpass LPF {inputTable, order, cutoff};
        GraphManager graphManager {LPF};

        graphManager.PrepareToPlay (sampleRate, in.size());

        // correct h(n)
        const Buffer correctOutput {0.5, 0.5, 0, 0};

        // actual h(n)
        auto out = graphManager.out();
        log.Record (areEqual (out, correctOutput, threshold), "ButterworthLowpass - impulse response: 1st-order, half Nyquist");
    }
    {
        // impulse response: 5th order, 7/13 Nyquist
        const int order {5};
        const double sampleRate {48000};
        const double cutoff {7./13 * sampleRate / 2};

        // x(n)
        const Buffer in {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
        LookupTable table {in, InterpolationStrategy::linear};
        TabPlay inputTable {table, false};
        ButterworthLowpass LPF {inputTable, order, cutoff};
        GraphManager graphManager {LPF};

        graphManager.PrepareToPlay (sampleRate, in.size());

        // correct h(n)
        const Buffer correctOutput
        {
            0.070639385346939, 0.326448047071038, 0.534489392765410, 0.271568409901628,
            -0.162342891804388, -0.144640600082430, 0.095054852116251, 0.065091083601007,
            -0.061295907280798, -0.024018015214201, 0.036930205168856, 0.006017836484006,
            -0.020711552345844, 0.000620026579369, 0.010875273471596, -0.002334583661579,
            -0.005338952616637, 0.002223404516366, 0.002422167951287, -0.001626359329572
        };

        // actual h(n)
        auto out = graphManager.out();
        log.Record (areEqual (out, correctOutput, threshold), "ButterworthLowpass - impulse response: 5th-order, 7/13 Nyquist");
    }
    {
        // coefficients: 1st-order, 1/11 Nyquist
        const int order {1};
        const double sampleRate {48000}; // arbitrary choice
        const double cutoff {sampleRate / 2 / 11}; // it's this ratio that's important

        Constant input {1}; // value will not be used
        ButterworthLowpass LPF {input, order, cutoff};
        GraphManager graphManager {LPF};

        // triggers computation of cascade section coefficients
        graphManager.PrepareToPlay (sampleRate, 1);

        const auto coefficients = LPF.coefficients();
        const std::vector<Buffer> referenceCoefficients
        {
            // first-order section
            {
                0.125704688355981,  0.125704688355981,
                1.,                -0.748590623288039
            }
        };

        log.Record (areEqual (coefficients, referenceCoefficients, threshold), "ButterworthLowpass - coefficients: 1st-order, 1/11 Nyquist");
    }
    {
        // coefficients: 2nd-order, 21/23 Nyquist
        const int order {2};
        const double sampleRate {48000}; // arbitrary choice
        const double cutoff {21./23 * sampleRate / 2}; // it's this ratio that's important

        Constant input {1}; // value will not be used
        ButterworthLowpass LPF {input, order, cutoff};
        GraphManager graphManager {LPF};

        // triggers computation of cascade section coefficients
        graphManager.PrepareToPlay (sampleRate, 1);

        const auto coefficients = LPF.coefficients();
        const std::vector<Buffer> referenceCoefficients
        {
            // 2nd-order section
            {
                0.824218294363041, 1.648436588726083, 0.824218294363041,
                1,                 1.617294929961796, 0.679578247490369
            }
        };

        log.Record (areEqual (coefficients, referenceCoefficients, threshold), "ButterworthLowpass - coefficients: 2nd-order, 21/23 Nyquist");
    }
    {
        // coefficients: 3rd-order, 11/17 Nyquist
        const int order {3};
        const double sampleRate {48000}; // arbitrary choice
        const double cutoff {11./17 * sampleRate / 2}; // it's this ratio that's important

        Constant input {1}; // value will not be used
        ButterworthLowpass LPF {input, order, cutoff};
        GraphManager graphManager {LPF};

        // triggers computation of cascade section coefficients
        graphManager.PrepareToPlay (sampleRate, 1);

        const auto coefficients = LPF.coefficients();
        const std::vector<Buffer> referenceCoefficients
        {
            // 1st-order section
            {
                0.617598931398104, 0.617598931398104,
                1.,                0.235197862796208
            },
            // 2nd-order section
            {
                0.499363320919930, 0.998726641839860, 0.499363320919930,
                1.,                0.615838639716813, 0.381614643962906
            }
        };

        log.Record (areEqual (coefficients, referenceCoefficients, threshold), "ButterworthLowpass - coefficients: 3rd-order, 11/17 Nyquist");
    }
    {
        // coefficients: 7th-order, 1/5 Nyquist
        const int order {7};
        const double sampleRate {48000}; // arbitrary choice
        const double cutoff {sampleRate / 2 / 5}; // it's this ratio that's important

        Constant input {1}; // value will not be used
        ButterworthLowpass LPF {input, order, cutoff};
        GraphManager graphManager {LPF};

        // triggers computation of cascade section coefficients
        graphManager.PrepareToPlay (sampleRate, 1);

        const auto coefficients = LPF.coefficients();
        const std::vector<Buffer> referenceCoefficients
        {
            // first-order section
            {
                0.245237275252786,  0.245237275252786,
                1,                 -0.509525449494429
            },
            // second-order section 1
            {
                0.084446378934837,  0.168892757869675, 0.084446378934837,
                1,                 -1.430882406486711, 0.768667922226061
            },
            // second-order section 2
            {
                0.069881472728803,  0.139762945457607, 0.069881472728803,
                1.,                -1.184090675388034, 0.463616566303247
            },
            // second-order section 3
            {
                0.062430039105262,  0.124860078210524, 0.062430039105262,
                1.000000000000000, -1.057831557951442, 0.307551714372491
            }
        };

        log.Record (areEqual (coefficients, referenceCoefficients, threshold), "ButterworthLowpass - coefficients: 7th-order, 1/5 Nyquist");
    }
}

#endif
