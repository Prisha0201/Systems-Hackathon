#include "console.hpp"
#include "input_buffer.hpp"
#include "command.hpp"
#include "world_state.hpp"
#include "executor.hpp"
#include <iostream>
#include <string>

void printHelp()
{
    std::cout << "  .quit       Shut down the world engine\n"
              << "  .help       Show this message\n"
              << "  .version    Show engine version\n"
              << "  .status     Show world status\n";
}

AppState handleSystemCommand(const std::string& command)
{
    if (command == ".quit")
    {
        return AppState::EXIT;
    }
    else if (command == ".help")
    {
        printHelp();
    }
    else if (command == ".version")
    {
        std::cout << "Chronicle v0.1 — Ironhold World Engine\n";
    }
    else if (command == ".status")
    {
        std::cout << "World: offline\n";
    }
    else
    {
        std::cout << "Unknown command: " << command << "\n"
                  << "Hint: Try .help\n";
        return AppState::UNKNOWN;
    }
    return AppState::RUNNING;
}

void consoleLoop()
{
    InputBuffer inputBuffer;
    WorldState worldState;

    while (true)
    {
        std::cout << "ironhold> ";

        std::string input;
        if (!std::getline(std::cin, input))
            break;

        inputBuffer.setInput(input);
        std::string command = inputBuffer.getInput();

        if (command.empty())
            continue;

        if (command[0] == '.')
        {
            AppState state = handleSystemCommand(command);

            if (state == AppState::EXIT)
                break;
        }
        else
        {
            Command cmd;
            ParseResult parseRes = parseCommand(command, cmd);
            if (parseRes.status == ParseStatus::SUCCESS)
            {
                executeCommand(cmd, worldState);
            }
            else
            {
                std::cout << parseRes.errorMessage << "\n";
            }
        }
    }
}
