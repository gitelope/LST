
#ifndef HighpassFilter_Tests_hpp
#define HighpassFilter_Tests_hpp

#include <filters/HighpassFilter.hpp>
#include <GraphManager.hpp>
#include <sampling/LookupTable.hpp>
#include <sampling/table lookup/TabPlay.hpp>
#include "../helper_functions.hpp"

void TestHighpassFilter (TestLog & log, const double threshold)
{
    {
        const double gain = 1024;
        const double frequency = 1./(2.*M_PI);
        const double sampleRate = 1; //samples per second

        const lst::Buffer input {1,2,3,2,1};
        const int framesPerBuffer = input.size();
        const lst::Buffer correctOutput {512,768,896,-64,-544, -784,-392,-196,-98,-49};

        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay inputTable(table,false);
        lst::HighpassFilter filter(frequency,gain,inputTable);
        lst::GraphManager graphManager(filter);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        auto out = graphManager.out();
        auto const & out2 = graphManager.out();
        out.append (out2);

        log.Record(areEqual(out, correctOutput, threshold), "HighpassFilter - test over two buffers");
    }
    {
        // make sure is alpha computed correctly
        // y[0] = (α * gain) * x[0]
        const double gain = 1;
        const double frequency = 1./(2.*M_PI);
        const double RC = 1./(2.*M_PI*frequency); // = 1
        const double sampleRate = 2;
        const double samplePeriod = 1./sampleRate; // = 0.5;
        const double alpha = RC/(samplePeriod+RC);

        // y[0] = α
        const lst::Buffer input {1};
        const int framesPerBuffer = input.size();
        const lst::Buffer correctOutput {alpha};

        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay inputTable(table,false);
        lst::HighpassFilter filter(frequency,gain,inputTable);
        lst::GraphManager graphManager(filter);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        log.Record(areEqual(graphManager.out(), correctOutput, threshold),"HighpassFilter - test computation of alpha");
    }
    /*
     {
     // generate tests for HighPassFilter
     auto x = std::vector<double>
     {1,2,3,2,1, 0,0,0,0,0};

     const double f = 1/(2.*M_PI);
     const double sr = 1;
     const double gain = 1024;

     const double RC = 1/(2.*M_PI*f);
     const double alpha = RC/(RC + 1./sr);
     std::cout << "alpha: " << alpha << std::endl;
     auto y = std::vector<double>(x.size());

     // y[i] = α * (y[i-1] + g * (x[i] - x[i-1]))
     y[0] = alpha * gain * x[0];
     std::cout << y[0] << " ";
     for(size_t i=1; i < x.size(); ++i)
     {
     y[i] = alpha * (y[i-1] + gain * (x[i] - x[i-1]));
     std::cout << y[i] << " ";
     }
     std::cout << std::endl;
     }
     */
}

#endif
