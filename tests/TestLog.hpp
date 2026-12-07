// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef TestLog_hpp
#define TestLog_hpp

#include <string>
#include <vector>

class TestLog
{
public:
    void Record(bool result, std::string const & testDescription);
    int successes() const;
    int failures() const;
    int testCount() const;
    double successRate() const;
    double failureRate() const;
    std::string formattedResults() const;
private:
    std::vector<std::string> descriptions;
    std::vector<char> results; // char, not bool, to avoid vector<bool>'s packed-bit specialization
    int successes_ {0};
    int failures_ {0};
};

#endif
