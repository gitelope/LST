
#ifndef VariableLowpassFilter_Tests_hpp
#define VariableLowpassFilter_Tests_hpp

#include <filters/VariableLowpassFilter.hpp>
#include <GraphManager.hpp>
#include <sampling/LookupTable.hpp>
#include <sampling/table lookup/TabPlay.hpp>
#include <math/Constant.hpp>
#include "../helper_functions.hpp"
#include <numbers>

void TestVariableLowpassFilter (TestLog & log, const double threshold)
{
    {
        // static cutoff frequency
        const double gain = 1024;
        lst::Constant frequency {1. / (2. * std::numbers::pi)};
        const double sampleRate = 1; //samples per second
        
        const auto input = std::vector<double>{1,2,3,2,1};
        const size_t framesPerBuffer = input.size();
        
        std::vector<double> correctOutput
        {512,1280,2176,2112,1568,  784,392,196,98,49};
        
        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay inputTable(table,false);
        lst::VariableLowpassFilter filter(frequency,gain,inputTable);
        lst::GraphManager graphManager(filter);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        
        // test handling of history by requesting more than one buffer
        auto out = graphManager.out();
        const auto out2 = graphManager.out();
        out.insert(std::end(out),std::begin(out2),std::end(out2));

        log.Record(areEqual(out, correctOutput, threshold),"VariableLowpassFilter - fixed cutoff");
    }
    {
        // variable cutoff frequency
        const double gain = 100000;
        const auto frequencies = std::vector<double>
        {
            1./(2.*M_PI),
            1./(8.*M_PI),
            1./(2.*M_PI),
            1./(3.*M_PI),
            1./(2.*M_PI),
            
            1./(3.*M_PI),
            1./(2.*M_PI),
            1./(3.*M_PI),
            1./(2.*M_PI),
            1./(8.*M_PI)
        };
        const double sampleRate = 1; //samples per second
        lst::LookupTable frequencyTable(frequencies, lst::InterpolationStrategy::linear);
        lst::TabPlay frequency(frequencyTable,false);

        const auto input = std::vector<double>{1,2,3,4,5};
        const size_t framesPerBuffer = input.size();
        
        const std::vector<double> correctOutput
        {
            50000,80000,190000,274000,387000,
            272200,236100,261660,330830,364664
        };
        
        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay inputTable(table,true); // looping enabled
        lst::VariableLowpassFilter filter(frequency,gain,inputTable);
        lst::GraphManager graphManager(filter);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        
        // test handling of history by requesting more than one buffer
        auto out = graphManager.out();
        const auto out2 = graphManager.out();
        out.insert(std::end(out),std::begin(out2),std::end(out2));

        log.Record(areEqual(out, correctOutput, threshold),"VariableLowpassFilter - variable cutoff");
    }
    {
        // make sure is alpha computed correctly
        // y[0] = (α * gain) * x[0]
        const double gain = 1;
        lst::Constant frequency(1./(2.*M_PI));
        const double RC = 1./(2.*M_PI*frequency.value()); // = 1
        const double sampleRate = 2;
        const double samplePeriod = 1./sampleRate; // = 0.5;
        const double alpha = samplePeriod/(samplePeriod+RC);
        
        // y[0] = α
        const auto input = std::vector<double>{1};
        const auto correctOutput = std::vector<double>{alpha};
        const size_t framesPerBuffer = input.size();

        lst::LookupTable table(input, lst::InterpolationStrategy::linear);
        lst::TabPlay inputTable(table,false);
        lst::VariableLowpassFilter filter(frequency,gain,inputTable);
        lst::GraphManager graphManager(filter);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        
        const auto out = graphManager.out();
        log.Record(areEqual(out, correctOutput, threshold),"VariableLowpassFilter - test computation of alpha");
    }
    /*
    {
        // generate tests for VariableLowpassFilter
        auto in = std::vector<double>
        {1,2,3,4,5, 1,2,3,4,5};
        
        const double sampleRate = 1;
        const double gain = 100000;
        
        const auto frequencies = std::vector<double>
        {
            1./(2.*M_PI),
            1./(8.*M_PI),
            1./(2.*M_PI),
            1./(3.*M_PI),
            1./(2.*M_PI),
            
            1./(3.*M_PI),
            1./(2.*M_PI),
            1./(3.*M_PI),
            1./(2.*M_PI),
            1./(8.*M_PI)
        };
        
        auto alpha = std::vector<double>();
        for(auto f : frequencies)
        {
            alpha.push_back(1./(sampleRate/(2*M_PI*f)+1));
            std::cout << alpha.back()<< " ";
        }
        std::cout << std::endl;
        
        auto out = std::vector<double>(in.size());
        
        out[0] = alpha[0] * gain * in[0];
        std::cout << out[0] << " ";
        for(size_t i=1; i < in.size(); ++i)
        {
            out[i] = (alpha[i] * gain) * in[i] + (1-alpha[i]) * out[i-1];
            std::cout << out[i] << " ";
        }
        std::cout << std::endl;
    }
    */
}

#endif
