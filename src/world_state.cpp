#include "world_state.hpp"

SpawnResult WorldState::spawnPlayer(const Player& player)
{
    if (players.find(player.id) != players.end())
    {
        return SpawnResult::DUPLICATE;
    }
    players[player.id] = player;
    return SpawnResult::SUCCESS;
}

std::vector<Player> WorldState::getAllPlayers() const
{
    std::vector<Player> result;
    result.reserve(players.size());
    for (const auto& [id, player] : players)
    {
        result.push_back(player);
    }
    return result;
}

size_t WorldState::getPlayerCount() const
{
    return players.size();
}
