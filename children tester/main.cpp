
#include "Add.h"
#include "Constant.h"
#include "Gain.h"
#include "SquareRoot.hpp"

#include <unordered_set>
#include <unordered_map>
#include <utility> // for make_pair
#include <cassert>
#include <iostream>

size_t AddSelfToScheduleAndReturnRank(Source & source, std::vector<std::vector<Source *>> & schedule, std::unordered_set<Source *> & alreadyVisited, std::unordered_map<Source *,size_t> & alreadyRanked)
{
    alreadyVisited.insert(&source); // prevent infinite looping through cycles
    auto listOfChildren = source.children();
    size_t rank = 0;
    if(listOfChildren.size() > 0)
    {
        for(auto child : listOfChildren)
        {
            if(alreadyVisited.find(child) == alreadyVisited.end()) // if not already visited
            {
                const auto childsRank = AddSelfToScheduleAndReturnRank(*child, schedule, alreadyVisited, alreadyRanked);
                if ( childsRank+1 > rank ) rank = childsRank+1;
            }
            else // child has been visited
            {
                // if visited child already ranked,
                auto search = alreadyRanked.find(child);
                if(search != alreadyRanked.end())
                {
                    const auto childsRank = search->second;
                    if ( childsRank+1 > rank ) rank = childsRank+1;
                }
            }
        }
    }
    if(schedule.size() < rank + 1) schedule.push_back({});
    assert(schedule.size() >= rank+1);

    schedule[rank].push_back(&source);
    //std::pair<Source*,size_t> pair(&source,rank);
    alreadyRanked.insert({&source,rank});
    return rank;
}

void RunTest_ParentAnd2Children();
void RunTest_Cycle();
void RunTest_UpmixingDiamond(); // up followed by down
void RunTest_DiamondWithCycle();

int main(int argc, const char * argv[])
{
    RunTest_ParentAnd2Children();
    RunTest_Cycle();
    RunTest_UpmixingDiamond();
    RunTest_DiamondWithCycle();
    return 0;
}

void RunTest_ParentAnd2Children()
{
    std::cout << std::endl;
    const double sampleRate = 48000;
    const size_t framesPerBuffer = 4;
    SharedSource a = std::make_shared<Constant>(6);
    SharedSource b = std::make_shared<Constant>(8);
    Add add(a,b);
    std::cout << "add: " << &add << std::endl;
    std::cout << "a: " << a.get() << ", b: " << b.get() << std::endl;
    
    auto childrenA = a->children();
    auto childrenB = b->children();
    auto childrenOfAdd = add.children();
    assert(childrenA.size()==0);
    assert(childrenB.size()==0);
    assert(childrenOfAdd.size()==2);

    //
    a->PrepareToPlay(sampleRate, framesPerBuffer);
    b->PrepareToPlay(sampleRate, framesPerBuffer);
    add.PrepareToPlay(sampleRate, framesPerBuffer);
    
    a->Render(0); // necessary?
    b->Render(0);
    add.Render(0);
    
    auto const & output = add.out();
    //

    for( const auto eachsample : output )
    {
        assert(eachsample==14);
    }
    
    std::vector<std::vector<Source *>> schedule;
    std::unordered_set<Source *> alreadyInserted;
    std::unordered_map<Source *, size_t> alreadyRanked;
    
    AddSelfToScheduleAndReturnRank(add, schedule, alreadyInserted, alreadyRanked);
    
    size_t row = 0;
    for(auto const & eachRow : schedule)
    {
        std::cout << "row " << row++ << ": ";
        for(auto const & eachPointer : eachRow)
        {
            std::cout << eachPointer << " ";
        }
        std::cout << std::endl;
    }
    assert(schedule[0][0] == a.get());
    assert(schedule[0][1] == b.get());
    assert(schedule[1][0] == &add);
}

void RunTest_Cycle()
{
    //  ^
    //  |
    //  *2
    // ^  |
    // |  v
    //  +
    //  ^
    //  |
    //  1
    //
    
    // out[n] = (1 + out[n-1]) * 2
    // out[0] = 2;
    std::cout << std::endl;
    //const double sampleRate = 48000;
    //const size_t framesPerBuffer = 1;
    SharedSource one = std::make_shared<Constant>(1);  // 0
    auto add = std::make_shared<Add>(); // 1
    auto addUpcast = SharedSource(add);
    SharedSource times2 = std::make_shared<Gain>(2.,addUpcast); // 2
    add->SetInputs(one,times2);

    std::cout << "times2: " << times2.get() << std::endl; // 2
    std::cout << "add: " << addUpcast.get() << std::endl; // 1
    std::cout << "one: " << one.get() << std::endl; // 0

    std::vector<std::vector<Source *>> schedule;
    std::unordered_set<Source *> alreadyInserted;
    std::unordered_map<Source*, size_t> alreadyRanked;
    
    AddSelfToScheduleAndReturnRank(*times2, schedule, alreadyInserted, alreadyRanked);
    
    size_t row = 0;
    for(auto const & eachRow : schedule)
    {
        std::cout << "row " << row++ << ": ";
        for(auto const & eachPointer : eachRow)
        {
            std::cout << eachPointer << " ";
        }
        std::cout << std::endl;
    }
    assert(schedule[0][0] == one.get());
    assert(schedule[1][0] == add.get());
    assert(schedule[2][0] == times2.get());
}

void RunTest_UpmixingDiamond()
{
    std::cout << std::endl;
    SharedSource nine = std::make_shared<Constant>(9);
    SharedSource sqrtA = std::make_shared<SquareRoot>(nine);
    SharedSource sqrtB = std::make_shared<SquareRoot>(nine);
    Add add(sqrtA,sqrtB);
    std::cout << "add: " << &add << std::endl;
    std::cout << "rootA: " << sqrtA.get() << ", rootB: " << sqrtB.get() << std::endl;
    std::cout << "nine: " << nine.get() << std::endl;

    std::vector<std::vector<Source *>> schedule;
    std::unordered_set<Source *> alreadyInserted;
    std::unordered_map<Source*,size_t> alreadyRanked;
    
    AddSelfToScheduleAndReturnRank(add, schedule, alreadyInserted, alreadyRanked);
    
    size_t row = 0;
    for(auto const & eachRow : schedule)
    {
        std::cout << "row " << row++ << ": ";
        for(auto const & eachPointer : eachRow)
        {
            std::cout << eachPointer << " ";
        }
        std::cout << std::endl;
    }
    assert(schedule[0][0] == nine.get());
    assert(schedule[1][0] == sqrtA.get());
    assert(schedule[1][1] == sqrtB.get());
    assert(schedule[2][0] == &add);
}

void RunTest_DiamondWithCycle()
{
    std::cout << std::endl;
    SharedSource one = std::make_shared<Constant>(1);
    auto addA_Derived = std::make_shared<Add>();
    SharedSource addA = SharedSource(addA_Derived);
    SharedSource addB = std::make_shared<Add>(one,addA);
    addA_Derived->SetInputs(one, addB);
    Add addC(addA,addB);
    std::cout << "addC: " << &addC << std::endl;
    std::cout << "addA: " << addA.get() << ", addB: " << addB.get() << std::endl;
    std::cout << "one: " << one.get() << std::endl;
    
    std::vector<std::vector<Source *>> schedule;
    std::unordered_set<Source *> alreadyInserted;
    std::unordered_map<Source*,size_t> alreadyRanked;
    
    AddSelfToScheduleAndReturnRank(addC, schedule, alreadyInserted, alreadyRanked);
    
    size_t row = 0;
    for(auto const & eachRow : schedule)
    {
        std::cout << "row " << row++ << ": ";
        for(auto const & eachPointer : eachRow)
        {
            std::cout << eachPointer << " ";
        }
        std::cout << std::endl;
    }
    assert(schedule[0][0] == one.get());
    assert(schedule[1][0] == addB.get());
    assert(schedule[2][0] == addA.get());
    assert(schedule[3][0] == &addC);
}
