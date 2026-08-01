#ifndef WORLD_STATE_HPP
#define WORLD_STATE_HPP

#include "pager.hpp"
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
    WorldState(const std::string& filename);
    ~WorldState();

    SpawnResult spawnPlayer(const Player& player);
    std::vector<Player> getAllPlayers() const;
    size_t getPlayerCount() const;

    void save();
    void load();
private:
    Pager pager;
    size_t playerCount;
    std::unordered_map<unsigned long long, Player> players;
};

#endif
