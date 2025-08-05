#include "StdinPipe.hpp"
#include <iostream>
#include <unistd.h>

namespace CLI
{

std::vector<std::string> StdinPipe ()
{
  std::vector<std::string> inputs;
  if ( isatty(fileno(stdin)) )
    return inputs;
  
  std::string inputLine;
  while ( getline(std::cin, inputLine) )
  {
    inputs.push_back(inputLine);
  }

  return inputs;
}

}
