#include "console.hpp"
#include "input_buffer.hpp"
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
    AppState state = AppState::RUNNING;

    while (state == AppState::RUNNING)
    {
        std::cout << "ironhold> ";
        std::string input;
        std::getline(std::cin, input);

        inputBuffer.setInput(input);
        std::string command = inputBuffer.getInput();

        if (command.empty())
        {
            continue;
        }

        if (command[0] == '.')
        {
            state = handleSystemCommand(command);
        }
        else
        {
            std::cout << "[World command queued: " << command << "]\n";
        }
    }
}