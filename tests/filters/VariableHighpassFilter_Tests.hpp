
#ifndef VariableHighpassFilter_Tests_hpp
#define VariableHighpassFilter_Tests_hpp

#include "VariableHighpassFilter.h"
#include "GraphManager.hpp"
#include "LookupTableNew.hpp"
#include "TabPlay.h"

void TestVariableHighpassFilter()
{
    {
        const double gain = 1024;
        const double sampleRate = 1; //samples per second
        Constant frequency( 1./(2.*M_PI) );

        auto input = std::vector<double>{1,2,3,2,1};
        const size_t framesPerBuffer = input.size();
        const auto correctOutput1 = std::vector<double>{512,768,896,-64,-544};
        const auto correctOutput2 = std::vector<double>{-784,-392,-196,-98,-49};

        LookupTableNew table(input);
        TabPlay tabPlay(&table,false);
        
        VariableHighpassFilter filter(&frequency,gain,&tabPlay);
        
        GraphManager graphManager(&filter);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        
        const auto out1 = graphManager.out();
        assert(areEqual(out1, correctOutput1, THRESHOLD));
        const auto out2 = graphManager.out();
        assert(areEqual(out2, correctOutput2, THRESHOLD));
    }
    {
        const double sampleRate = 1; //samples per second
        const double gain = 100000;
        const auto frequencies = std::vector<double>
        {
            1/(2.*M_PI),
            2./(M_PI),
            1/(2.*M_PI),
            2./(M_PI),
            1/(2.*M_PI),
            
            2./(M_PI),
            1/(2.*M_PI),
            2./(M_PI),
            1/(2.*M_PI),
            2./(M_PI)
        };
        LookupTableNew frequencyTable(frequencies);
        TabPlay frequency(&frequencyTable,false); // no repeat
        
        auto input = std::vector<double>{1,2,3,4,5};
        const size_t framesPerBuffer = input.size();
        const auto correctOutput1 = std::vector<double>{50000,30000,65000,33000,66500};
        const auto correctOutput2 = std::vector<double>{-66700,16650,23330,61665,32333};
        
        LookupTableNew table(input);
        TabPlay inputTable(&table,true); // looping enabled
        
        VariableHighpassFilter filter(&frequency,gain,&inputTable);
        
        GraphManager graphManager(&filter);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        
        const auto out1 = graphManager.out();
        assert(areEqual(out1, correctOutput1, THRESHOLD));
        const auto out2 = graphManager.out();
        assert(areEqual(out2, correctOutput2, THRESHOLD));
    }
    {
        // make sure is alpha computed correctly
        // y[0] = (α * gain) * x[0]
        const double gain = 1;
        Constant frequency( 1./(2.*M_PI) );
        const double RC = 1./(2.*M_PI*frequency.value()); // = 1
        const double sampleRate = 2;
        const double samplePeriod = 1./sampleRate; // = 0.5;
        const double alpha = RC/(samplePeriod+RC);

        // y[0] = α
        const auto input = std::vector<double>{1};
        const size_t framesPerBuffer = input.size();
        const auto correctOutput = std::vector<double>{alpha};
        
        LookupTableNew table(input);
        TabPlay inputTable(&table,false);
        
        VariableHighpassFilter filter(&frequency,gain,&inputTable);
        
        GraphManager graphManager(&filter);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        
        const auto out = graphManager.out();
        assert(areEqual(out, correctOutput, THRESHOLD));
    }
    /*
    {
        // generate tests for VariableHighpassFilter
        // y[i] = α[i] * (y[i-1] + g * (x[i] - x[i-1]))
        auto x = std::vector<double>
        {1,2,3,4,5, 1,2,3,4,5};
        
        const double sampleRate = 1;
        const double gain = 100000;
        
//        auto alpha = std::vector<double>{0.1,0.2,0.3,0.4,0.5, 0.6,0.5,0.4,0.3,0.2};
//        auto f = std::vector<double>();
//        for(auto eachAlpha : alpha)
//        {
//            f.emplace_back((1./eachAlpha-1.)*sr/(2.*M_PI));
//            std::cout << f.back() << " ";
//        }
//        std::cout << std::endl;

        auto y = std::vector<double>(x.size());
        
        const auto f = std::vector<double>
        {
            1/(2.*M_PI),
            2./(M_PI),
            1/(2.*M_PI),
            2./(M_PI),
            1/(2.*M_PI),
            
            2./(M_PI),
            1/(2.*M_PI),
            2./(M_PI),
            1/(2.*M_PI),
            2./(M_PI)
        };
        auto alpha = std::vector<double>();
        for(auto eachFrequency : f)
        {
            alpha.emplace_back(1./(1.+(2.*M_PI*eachFrequency)/sampleRate));
        }
        
        y[0] = alpha[0] * gain * x[0];
        std::cout << "out: " << y[0] << " ";
        for(size_t i=1; i < x.size(); ++i)
        {
            y[i] = alpha[i] * (y[i-1] + gain * (x[i] - x[i-1]));
            std::cout << y[i] << " ";
        }
        std::cout << std::endl;
    }
     */
}

#endif
