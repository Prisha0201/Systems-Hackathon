#ifndef PLAYER_HPP
#define PLAYER_HPP

#include <string>
#include "entity.hpp"

struct Player
{
    unsigned long long id{0};
    std::string username;
    std::string email;

    Player() = default;
    Player(unsigned long long id,const std::string& username,const std::string& email):id(id),username(username),email(email){}
    PlayerRecord toRecord() const
    {
        return PlayerRecord(static_cast<uint32_t>(id),username,email);
    }    
    static Player fromRecord(const PlayerRecord& record)
    {
        return Player(record.id,record.username,record.email);
    }
};

#endif
