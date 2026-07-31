#ifndef PLAYER_HPP
#define PLAYER_HPP

#include <string>

struct Player
{
    unsigned long long id{0};
    std::string username;
    std::string email;
};

#endif
