#ifndef WORLD_STATE_HPP
#define WORLD_STATE_HPP

#include "player.hpp"
#include <unordered_map>
#include <vector>
#include <cstddef>

enum class SpawnResult
{
    SUCCESS,
    DUPLICATE
};

class WorldState
{
public:
    SpawnResult spawnPlayer(const Player& player);
    std::vector<Player> getAllPlayers() const;
    size_t getPlayerCount() const;

private:
    std::unordered_map<unsigned long long, Player> players;
};

#endif
