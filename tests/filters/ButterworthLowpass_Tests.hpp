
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
        log.Record (areEqual (out, correctOutput, threshold), "ButterworthLowpass - first order, half Nyquist");
    }
}

#endif
