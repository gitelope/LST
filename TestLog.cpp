
#include "TestLog.hpp"
#include <cassert>

void TestLog::Record(bool result, std::string const & description)
{
    descriptions.emplace_back(description);
    results.emplace_back(result);
    if(result==true) successes_++;
    else failures_++;
}
unsigned int TestLog::successes() const { return successes_; }
unsigned int TestLog::failures() const { return failures_; }
unsigned int TestLog::testCount() const { return successes_+failures_; }
double TestLog::successRate() const
{
    return successes() / static_cast<double>(testCount());
}
double TestLog::failureRate() const
{
    return failures() / static_cast<double>(testCount());
}
std::string TestLog::formattedResults() const
{
    std::string output;
    assert(descriptions.size()==results.size());
    for(size_t i=0; i<descriptions.size(); ++i)
    {
        output += (results[i]==true ? "pass - " : "fail - ") + descriptions[i] + "\n";
    }
    output += "\n" + std::to_string(testCount()) + " tests in total.\n";
    if(failures() == 0)
    {
        output += "*** All tests pass. ***\n";
    }
    else
    {
        output += "*** " + std::to_string(failures()) + " *** " + (failures()==1 ? " test" : " tests") + " failed.\n";
        output += "failure rate: " + std::to_string(100. * failureRate()) + "%\n";
    }
    return output;
}
