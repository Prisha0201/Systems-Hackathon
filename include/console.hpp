#ifndef CONSOLE_HPP
#define CONSOLE_HPP

#include <string>
#include "application_state.hpp"

void printHelp();
AppState handleSystemCommand(const std::string& command);
void consoleLoop();

#endif 