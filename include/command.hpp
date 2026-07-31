#ifndef COMMAND_HPP
#define COMMAND_HPP

#include <string>

enum class CommandType
{
    UNKNOWN,
    SPAWN,
    LIST
};

enum class EntityType
{
    UNKNOWN,
    PLAYER
};

enum class ParseStatus
{
    SUCCESS,
    SYNTAX_ERROR
};

struct Command
{
    CommandType type{CommandType::UNKNOWN};
    EntityType entityType{EntityType::UNKNOWN};
    unsigned long long id{0};
    std::string username;
    std::string email;
};

struct ParseResult
{
    ParseStatus status{ParseStatus::SYNTAX_ERROR};
    std::string errorMessage;
};

ParseResult parseCommand(const std::string& input, Command& outCmd);

#endif
