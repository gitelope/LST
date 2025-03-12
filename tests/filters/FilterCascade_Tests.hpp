
#ifndef FilterCascade_Tests_hpp
#define FilterCascade_Tests_hpp

#include <Source.hpp>
#include <filters/FilterCascade.hpp>
#include <GraphManager.hpp>
#include <sampling/LookupTable.hpp>
#include <sampling/table_lookup/TabPlay.hpp>
#include "../helper_functions.hpp"

/*FilterCascade is abstract since it has a pure virtual BuildCascade (double sampleRate), so we subclass it to test it*/

void TestFilterCascade (TestLog & log, const double threshold)
{
    {
        // single biquad, impulse response

        class TestClass : public FilterCascade
        {
        public:
            TestClass (Source & input) : FilterCascade (input) {}
        private:
            void BuildSections ([[maybe_unused]] double sampleRate) override
            {
                AddBiquad (4, 5, 6, 2, 3); /*b0, b1, b2, a1, a2*/
            }
        };

        // x(n)
        const Buffer in {1,0,0,0,0};
        LookupTable table {in, InterpolationStrategy::linear};
        TabPlay inputTable {table, false};
        TestClass filterCascade {inputTable};
        GraphManager graphManager {filterCascade};

        graphManager.PrepareToPlay (1, in.size());

        // correct h(n)
        const Buffer correctOutput {4, -3, 0, 9, -18};

        // actual h(n)
        auto out = graphManager.out();
        log.Record (areEqual (out, correctOutput, threshold), "FilterCascade - single biquad");
    }
    {
        // cascade of two biquads, impulse response

        class TestClass : public FilterCascade
        {
        public:
            TestClass (Source & input) : FilterCascade (input) {}
        private:
            void BuildSections ([[maybe_unused]] double sampleRate) override
            {
                // filter 1: b0, b1, b2, a1, a2
                AddBiquad (4, 5, 6, 2, 3);

                // filter 2: b0, b1, b2, a1, a2
                AddBiquad (2, 4, 6, 3, 5);
            }
        };

        // x(n)
        const Buffer in {1,0,0,0,0};
        LookupTable table {in, InterpolationStrategy::linear};
        TabPlay inputTable {table, false};
        TestClass filterCascade {inputTable};
        GraphManager graphManager {filterCascade};

        graphManager.PrepareToPlay (1, in.size());

        // correct h(n)
        const Buffer correctOutput {8, -14, 14, 28, -154};

        // actual h(n)
        auto out = graphManager.out();
        log.Record (areEqual (out, correctOutput, threshold), "FilterCascade - two biquads");
    }
    {
        // cascade of two biquads, impulse response, two buffers

        class TestClass : public FilterCascade
        {
        public:
            TestClass (Source & input) : FilterCascade (input) {}
        private:
            void BuildSections ([[maybe_unused]] double sampleRate) override
            {
                // filter 1: b0, b1, b2, a1, a2
                AddBiquad (4, 5, 6, 2, 3);

                // filter 2: b0, b1, b2, a1, a2
                AddBiquad (2, 4, 6, 3, 5);
            }
        };

        // x(n)
        const Buffer in {1,0,0,0,0};
        LookupTable table {in, InterpolationStrategy::linear};
        TabPlay inputTable {table, false};
        TestClass filterCascade {inputTable};
        GraphManager graphManager {filterCascade};

        graphManager.PrepareToPlay (1, in.size());

        // correct h(n)
        const Buffer correctOutput
        {
            8, -14, 14, 28, -154,
            322, -196, -1022, 4046, -7028
        };

        // actual h(n)
        auto out = graphManager.out();
        auto const & out2 = graphManager.out();
        out.append (out2);
        log.Record (areEqual (out, correctOutput, threshold), "FilterCascade - two biquads, two buffers of output");
    }
    {
        // cascade of one first-order section and one biquad, impulse response, two buffers

        class TestClass : public FilterCascade
        {
        public:
            TestClass (Source & input) : FilterCascade (input) {}
        private:
            void BuildSections ([[maybe_unused]] double sampleRate) override
            {
                // first-order filter: b0, b1,, a1
                AddFirstOrderFilter (5, 7, 3);

                // biquad: b0, b1, b2, a1, a2
                AddBiquad (2, 4, 6, 3, 5);
            }
        };

        // x(n)
        const Buffer in {1,0,0,0,0};
        LookupTable table {in, InterpolationStrategy::linear};
        TabPlay inputTable {table, false};
        TestClass filterCascade {inputTable};
        GraphManager graphManager {filterCascade};

        graphManager.PrepareToPlay (1, in.size());

        // correct h(n)
        const Buffer correctOutput
        {
            10, -26, 74, -188, 482, -1370,
            4292, -13802, 43274, -130796
        };

        // actual h(n)
        auto out = graphManager.out();
        auto const & out2 = graphManager.out();
        out.append (out2);
        log.Record (areEqual (out, correctOutput, threshold), "FilterCascade - one first-order section and one biquad, two buffers of output");
    }
    {
        // cascade of two biquads, impulse response
        // one partial buffer followed by one full buffer

        class TestClass : public FilterCascade
        {
        public:
            TestClass (Source & input) : FilterCascade (input) {}
        private:
            void BuildSections ([[maybe_unused]] double sampleRate) override
            {
                // filter 1: b0, b1, b2, a1, a2
                AddBiquad (4, 5, 6, 2, 3);

                // filter 2: b0, b1, b2, a1, a2
                AddBiquad (2, 4, 6, 3, 5);
            }
        };

        // x(n)
        const Buffer in {1,0,0,0,0};
        const int partialBlockSize {in.size() - 1};
        LookupTable table {in, InterpolationStrategy::linear};
        TabPlay inputTable {table, false};
        TestClass filterCascade {inputTable};
        GraphManager graphManager {filterCascade};

        graphManager.PrepareToPlay (1, in.size());

        // correct h(n)
        const Buffer correctOutput1 {8, -14, 14, 28};
        const Buffer correctOutput2 {-154, 322, -196, -1022, 4046};

        // actual h(n)
        const auto out1 = graphManager.out(1,partialBlockSize);
        const auto out2 = graphManager.out();

        log.Record (areEqual (out1, correctOutput1, partialBlockSize, threshold)
                    &&
                    areEqual (out2, correctOutput2, threshold),
                    "FilterCascade - two biquads, one partial buffer then one full buffer");
    }
    {
        // cascade of two biquads, impulse response
        // one full buffer followed by one partial buffer

        class TestClass : public FilterCascade
        {
        public:
            TestClass (Source & input) : FilterCascade (input) {}
        private:
            void BuildSections ([[maybe_unused]] double sampleRate) override
            {
                // filter 1: b0, b1, b2, a1, a2
                AddBiquad (4, 5, 6, 2, 3);

                // filter 2: b0, b1, b2, a1, a2
                AddBiquad (2, 4, 6, 3, 5);
            }
        };

        // x(n)
        const Buffer in {1,0,0,0,0};
        const int partialBlockSize {in.size() - 1};
        LookupTable table {in, InterpolationStrategy::linear};
        TabPlay inputTable {table, false};
        TestClass filterCascade {inputTable};
        GraphManager graphManager {filterCascade};

        graphManager.PrepareToPlay (1, in.size());

        // correct h(n)
        const Buffer correctOutput1 {8, -14, 14, 28, -154};
        const Buffer correctOutput2 {322, -196, -1022, 4046};

        // actual h(n)
        const auto out1 = graphManager.out();
        const auto out2 = graphManager.out(1,partialBlockSize);

        log.Record (areEqual (out1, correctOutput1, threshold)
                    &&
                    areEqual (out2, correctOutput2, partialBlockSize, threshold),
                    "FilterCascade - two biquads, one full buffer then one partial buffer");
    }
    {
        // cascade of two biquads
        // one buffer, call to PrepareToPlay (with same sample rate and buffer size should reset filter memory), one buffer

        class TestClass : public FilterCascade
        {
        public:
            TestClass (Source & input) : FilterCascade (input) {}
        private:
            void BuildSections ([[maybe_unused]] double sampleRate) override
            {
                // filter 1: b0, b1, b2, a1, a2
                AddBiquad (4, 5, 6, 2, 3);

                // filter 2: b0, b1, b2, a1, a2
                AddBiquad (2, 4, 6, 3, 5);
            }
        };

        // x(n)
        const Buffer in {1,0,0,0,0};
        LookupTable table {in, InterpolationStrategy::linear};
        TabPlay inputTable {table, true}; // repeat the impulse
        TestClass filterCascade {inputTable};
        GraphManager graphManager {filterCascade};

        const double sampleRate {1.};
        const int bufferSize {in.size()};

        graphManager.PrepareToPlay (sampleRate, bufferSize);

        // correct h(n)
        const Buffer correctOutput
        {
            8, -14, 14, 28, -154,
            8, -14, 14, 28, -154
        };

        // actual h(n)
        auto out = graphManager.out();

        // second call to PrepareToPlay (with identical parameters) should reset filter memory
        graphManager.PrepareToPlay (sampleRate, bufferSize);

        auto const & out2 = graphManager.out();
        out.append (out2);

        log.Record (areEqual (out, correctOutput, threshold), "FilterCascade - two biquads, one buffer, PrepareToPlay (same sample rate), one buffer");
    }

}

#endif
