#include "entity.hpp"

void serializePlayer(const PlayerRecord& player, uint8_t* buffer)
{
    std::memcpy(buffer, &player.id, sizeof(player.id)); 
    std::memcpy(buffer + 4, player.username, 32);      
    std::memcpy(buffer + 36, player.email, 255);       
}

PlayerRecord deserializePlayer(const uint8_t* buffer) 
{
    PlayerRecord player;
    std::memcpy(&player.id, buffer, sizeof(player.id)); 
    std::memcpy(player.username, buffer + 4, 32);     
    std::memcpy(player.email, buffer + 36, 255);      
    return player;
}

