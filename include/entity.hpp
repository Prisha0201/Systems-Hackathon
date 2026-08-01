#ifndef ENTITY_HPP
#define ENTITY_HPP

#include <cstdint>
#include <cstring>
#include <string>

struct PlayerRecord
{
    uint32_t id;
    char username[32];
    char email[255];

    PlayerRecord(): id(0)
    {
        std::memset(username,0,sizeof(username));
        std::memset(email,0,sizeof(email));

    }

    PlayerRecord(uint32_t id, const std::string& username, const std::string& email): id(id)
    {
        std::memset(this->username,0,sizeof(this->username));
        std::memset(this->email,0,sizeof(this->email));
        std::strncpy(this->username,username.c_str(),sizeof(this->username)-1);
        std::strncpy(this->email,email.c_str(),sizeof(this->email)-1);
    }
};

void serializePlayer(const PlayerRecord& player,uint8_t* buffer);
PlayerRecord deserializePlayer(const uint8_t* buffer);

#endif