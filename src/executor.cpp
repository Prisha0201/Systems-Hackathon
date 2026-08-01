#include "executor.hpp"
#include <iostream>

void executeCommand(const Command& cmd, WorldState& worldState)
{
    if (cmd.type == CommandType::SPAWN)
    {
        if (cmd.entityType == EntityType::PLAYER)
        {
            Player p{cmd.id, cmd.username, cmd.email};
            SpawnResult res = worldState.spawnPlayer(p);
            if (res == SpawnResult::SUCCESS)
            {
                std::cout << "Spawned.\n";
            }
            else if (res == SpawnResult::DUPLICATE)
            {
                std::cout << "Error: Entity already exists.\n";
            }
        }
    }
    else if (cmd.type == CommandType::LIST)
    {
        if (cmd.entityType == EntityType::PLAYER)
        {
            auto players = worldState.getAllPlayers();
            for (const auto& p : players)
            {
                std::cout << "[" << p.id << "] " << p.username << " <" << p.email << ">\n";
            }
            std::cout << players.size() << " entities.\n";
        }
    }
}
