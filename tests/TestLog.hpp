
#ifndef TestLog_hpp
#define TestLog_hpp

#include <string>
#include <vector>

class TestLog
{
public:
	TestLog();
    void Record(bool result, std::string const & testDescription);
    unsigned int successes() const;
    unsigned int failures() const;
    unsigned int testCount() const;
    double successRate() const;
    double failureRate() const;
    std::string formattedResults() const;
private:
    std::vector<std::string> descriptions;
    std::vector<char> results; // b/c vector<bool> is no good.
    unsigned int successes_;
    unsigned int failures_;
};

#endif
