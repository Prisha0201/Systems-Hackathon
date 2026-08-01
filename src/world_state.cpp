#include "world_state.hpp"
#include "entity.hpp"
#include <stdexcept>

WorldState::WorldState(const std::string& filename):pager(filename),playerCount(0)
{
    load();
}

WorldState::~WorldState()
{
    save();
}

SpawnResult WorldState::spawnPlayer(const Player& player)
{
    if (players.find(player.id) != players.end())
    {
        return SpawnResult::DUPLICATE;
    }

    if (playerCount >= MAX_ENTITIES)
    {
        throw std::runtime_error("Maximum number of entities reached.");
    }

    players[player.id] = player;

    uint8_t buffer[ENTITY_SIZE];
    serializePlayer(player.toRecord(), buffer);
    void* slot = pager.entitySlot(playerCount);
    std::memcpy(slot, buffer, ENTITY_SIZE);
    playerCount++;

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
    return playerCount;
}

void WorldState::save()
{
    pager.close();
}

void WorldState::load()
{
    size_t fileSize = pager.getFileSize();
    if (fileSize % ENTITY_SIZE != 0)
    {
        throw std::runtime_error("Corrupted file: size is not a multiple of ENTITY_SIZE.");
    }

    playerCount = fileSize / ENTITY_SIZE;

    for (size_t i = 0; i < playerCount; ++i)
    {
        uint8_t buffer[ENTITY_SIZE];
        void* slot = pager.entitySlot(i);
        std::memcpy(buffer, slot, ENTITY_SIZE);

        PlayerRecord record = deserializePlayer(buffer);
        Player player = Player::fromRecord(record);
        players[player.id] = player;
    }
}
