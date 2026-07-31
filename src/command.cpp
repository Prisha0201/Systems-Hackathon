#include "command.hpp"
#include <sstream>
#include <vector>
#include <algorithm>
#include <cctype>
#include <stdexcept>

static std::string toUpper(const std::string& str)
{
    std::string upper = str;
    std::transform(upper.begin(), upper.end(), upper.begin(),
                   [](unsigned char c) { return std::toupper(c); });
    return upper;
}

ParseResult parseCommand(const std::string& input, Command& outCmd)
{
    outCmd = Command{};
    std::stringstream ss(input);
    std::vector<std::string> tokens;
    std::string token;

    while (ss >> token)
    {
        tokens.push_back(token);
    }

    if (tokens.empty())
    {
        return {ParseStatus::SYNTAX_ERROR, "Error: Empty command."};
    }

    std::string action = toUpper(tokens[0]);

    if (action == "SPAWN")
    {
        if (tokens.size() < 2)
        {
            return {ParseStatus::SYNTAX_ERROR, "Error: Syntax error: expected entity type."};
        }

        std::string entityStr = toUpper(tokens[1]);
        if (entityStr != "PLAYER")
        {
            return {ParseStatus::SYNTAX_ERROR, "Error: Unknown entity type for SPAWN command."};
        }

        if (tokens.size() < 3)
        {
            return {ParseStatus::SYNTAX_ERROR, "Error: ID must be positive."};
        }

        
        std::string idStr = tokens[2];
        long long parsedId = 0;
        try
        {
            size_t idx = 0;
            parsedId = std::stoll(idStr, &idx);
            if (idx != idStr.size())
            {
                return {ParseStatus::SYNTAX_ERROR, "Error: ID must be positive."};
            }
        }
        catch (...)
        {
            return {ParseStatus::SYNTAX_ERROR, "Error: ID must be positive."};
        }

        if (parsedId <= 0)
        {
            return {ParseStatus::SYNTAX_ERROR, "Error: ID must be positive."};
        }

        if (tokens.size() < 4)
        {
            return {ParseStatus::SYNTAX_ERROR, "Error: Syntax error: expected username argument."};
        }

        std::string username = tokens[3];
        if (username.size() > 32)
        {
            return {ParseStatus::SYNTAX_ERROR, "Error: username too long (max 32 chars)."};
        }

        if (tokens.size() < 5)
        {
            return {ParseStatus::SYNTAX_ERROR, "Error: Syntax error: expected email argument."};
        }

        std::string email = tokens[4];
        if (email.size() > 255)
        {
            return {ParseStatus::SYNTAX_ERROR, "Error: email too long (max 255 chars)."};
        }

        if (tokens.size() > 5)
        {
            return {ParseStatus::SYNTAX_ERROR, "Error: Syntax error: too many arguments for SPAWN PLAYER."};
        }

        outCmd.type = CommandType::SPAWN;
        outCmd.entityType = EntityType::PLAYER;
        outCmd.id = static_cast<unsigned long long>(parsedId);
        outCmd.username = username;
        outCmd.email = email;

        return {ParseStatus::SUCCESS, ""};
    }
    else if (action == "LIST")
    {
        if (tokens.size() < 2)
        {
            return {ParseStatus::SYNTAX_ERROR, "Error: Syntax error: expected entity type for LIST."};
        }

        std::string entityStr = toUpper(tokens[1]);
        if (entityStr != "PLAYERS" && entityStr != "PLAYER")
        {
            return {ParseStatus::SYNTAX_ERROR, "Error: Unknown entity type for LIST command."};
        }

        if (tokens.size() > 2)
        {
            return {ParseStatus::SYNTAX_ERROR, "Error: Syntax error: too many arguments for LIST PLAYERS."};
        }

        outCmd.type = CommandType::LIST;
        outCmd.entityType = EntityType::PLAYER;

        return {ParseStatus::SUCCESS, ""};
    }

    return {ParseStatus::SYNTAX_ERROR, "Error: Unknown command."};
}
