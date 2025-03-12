
#include <math/Constant.hpp>
#include <filters/Butterworth/ButterworthLowpass.hpp>
#include <GraphManager.hpp>
#include <sampling/LookupTable.hpp>
#include <sampling/table_lookup/TabPlay.hpp>
#include "../helper_functions.hpp"

#ifndef ButterworthLowpass_Tests_hpp
#define ButterworthLowpass_Tests_hpp

void TestButterworthLowpass (TestLog & log, const double threshold)
{
    {
        // first order, half Nyquist
        const int order {1};
        const double sampleRate {48000};
        const double cutoff {sampleRate / 4.};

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
        log.Record (areEqual (out, correctOutput, threshold), "ButterworthLowpass - first order, half Nyquist, impulse response");
    }
    {
        // 7th-order, 1/5 Nyquist
        const int order {7};
        const double sampleRate {48000}; // arbitrary choice
        const double cutoff {sampleRate / 2. / 5.}; // it's this ratio that's important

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

        log.Record (areEqual (coefficients, referenceCoefficients, threshold), "ButterworthLowpass - 7th-order, 1/5 Nyquist, coefficients");
    }
}

#endif
