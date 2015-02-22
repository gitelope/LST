#ifndef ADDER_H
#define ADDER_H

#include <vector>
#include <memory>
#include "Source.h"

class Adder :  public Source{
public:
	
    Adder(std::shared_ptr<Source> & A,
          std::shared_ptr<Source> & B,
          std::size_t framesPerBuffer);
	std::vector<double> const & out();
    void ResetVisitedStatus();

private:
	
    void Add(std::vector<double> const & A, std::vector<double> const & B);
    
    std::shared_ptr<Source> sourceA;
    std::shared_ptr<Source> sourceB;
    std::vector<double> buffer;
    bool alreadyVisited;
};

#endif
