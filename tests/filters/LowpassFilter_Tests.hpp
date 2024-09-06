
#ifndef LowpassFilter_Tests_hpp
#define LowpassFilter_Tests_hpp

#include <filters/LowpassFilter.hpp>
#include <GraphManager.hpp>
#include <sampling/LookupTable.hpp>
#include <sampling/table lookup/TabPlay.hpp>
#include "../helper_functions.hpp"

void TestLowpassFilter (TestLog & log, const double threshold)
{
    // simple IIR lowpass filter with input gain
    // y[i] = (α * gain) * x[i] + (1-α) * y[i-1])

    {
        // generate tests for Lowpass Filter
        const bool display = false;

        const lst::Buffer in {1,2,3,2,1, 0,0,0,0,0};

        const double f = 1/(2.*M_PI);
        const double sr = 1;
        const double gain = 1024;

        const double RC = 1/(2.*M_PI*f);
        const double alpha = (1/sr)/(1/sr + RC);
        if (display) std::cout << "\nalpha: " << alpha << std::endl;
        lst::Buffer out (in.size());

        out[0] = alpha * gain * in[0];
        if (display) std::cout << "out: " << out[0] << " ";
        for (int i=1; i < in.size(); ++i)
        {
            out[i] = (alpha * gain) * in[i] + (1-alpha) * out[i-1];
            if (display) std::cout << out[i] << " ";
        }
        if (display) std::cout << '\n' << std::endl;
    }

    {
        const double gain = 1024;
        const double frequency = 1./(2.*M_PI);
        const double sampleRate = 1; //samples per second

        const lst::Buffer input {1,2,3,2,1};
        const int framesPerBuffer = input.size();

        const lst::Buffer correctOutput
        {
            512, 1280, 2176, 2112, 1568,
            784, 392, 196, 98, 49
        };

        lst::LookupTable table (input, lst::InterpolationStrategy::linear);
        lst::TabPlay inputTable (table,false);
        lst::LowpassFilter filter (frequency,gain,inputTable);
        lst::GraphManager graphManager (filter);
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

        auto out = graphManager.out();
        auto const & out2 = graphManager.out();

        out.append (out2);
        log.Record (areEqual (out, correctOutput, threshold),"LowpassFilter - test over two buffers");
    }
    {
        // make sure alpha is computed correctly
        const double gain = 1;
        const double frequency = 1./(2.*M_PI);
        const double RC = 1./(2.*M_PI*frequency); // = 1
        const double sampleRate = 2;
        const double samplePeriod = 1./sampleRate; // = 0.5;
        const double alpha = samplePeriod/(samplePeriod+RC);

        // y[0] = α
        const lst::Buffer input {1};
        const int framesPerBuffer = input.size();
        const lst::Buffer correctOutput {alpha};

        lst::LookupTable table (input, lst::InterpolationStrategy::linear);
        lst::TabPlay inputTable (table,false);

        lst::LowpassFilter filter (frequency,gain,inputTable);

        lst::GraphManager graphManager(filter);
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

        log.Record (areEqual (graphManager.out(), correctOutput, threshold),"LowpassFilter - test computation of alpha");
    }
    {
        const double gain = 1024;
        const double frequency = 1./(2.*M_PI);
        const double sampleRate = 1; //samples per second

        const lst::Buffer input {1,2,3,2,1,0};
        const int blockSize = input.size();
        const int partialBlockSize = 4;

        const lst::Buffer correctOutput1 {512, 1280, 2176, 2112};
        const lst::Buffer correctOutput2 {1568, 784, 392, 196, 98, 49};

        lst::LookupTable table (input, lst::InterpolationStrategy::linear);
        lst::TabPlay inputTable (table,false);
        lst::LowpassFilter filter (frequency,gain,inputTable);
        lst::GraphManager graphManager (filter);
        graphManager.PrepareToPlay (sampleRate, blockSize);

        // partial block
        const auto out1 = graphManager.out (1,partialBlockSize);
        // full block
        const auto out2 = graphManager.out();

        log.Record (areEqual (out1, correctOutput1, partialBlockSize, threshold)
                    &&
                    areEqual (out2, correctOutput2, threshold),
                    "LowpassFilter - partial block, full block");
    }
}

/*
{
    // generate tests for LowpassFilter
    auto in = lst::Buffer
    {1,2,3,2,1, 0,0,0,0,0};

    const double f = 1/(2.*M_PI);
    const double sr = 1;
    const double gain = 1024;

    const double RC = 1/(2.*M_PI*f);
    const double alpha = (1/sr)/(1/sr + RC);
    std::cout << "alpha: " << alpha << std::endl;
    auto out = std::vector<double>(in.size());

    out[0] = alpha * gain * in[0];
    std::cout << out[0] << " ";
    for(size_t i=1; i < in.size(); ++i)
    {
        out[i] = (alpha * gain) * in[i] + (1-alpha) * out[i-1];
        std::cout << out[i] << " ";
    }
    std::cout << std::endl;
}
*/

#endif
