#ifndef EXECUTOR_HPP
#define EXECUTOR_HPP

#include "command.hpp"
#include "world_state.hpp"

void executeCommand(const Command& cmd, WorldState& worldState);

#endif
