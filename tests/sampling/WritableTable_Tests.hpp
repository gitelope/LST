
#ifndef WriteableTable_Tests_hpp
#define WriteableTable_Tests_hpp

#include "WritableTable.h"

void TestWritableTable()
{
    // replace with several vectors of random doubles of random length
    const std::vector<double> input = {1,9,3,8,4,7,2,5};
    WritableTable table(input);
    
    for(size_t i = 0; i<input.size(); i++)
    {
        assert(areEqual(table.amplitudeViaWholeNumberSample(i), input.at(i), THRESHOLD));
    }
}

#endif
