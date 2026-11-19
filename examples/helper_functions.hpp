#ifndef helper_functions_hpp
#define helper_functions_hpp

#include <filesystem>
#include <string>

void Print (std::string const &);

// The path of a file in examples/soundFiles
std::filesystem::path soundFilePath (std::string const & name);

#endif
