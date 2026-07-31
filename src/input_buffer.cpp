#include "input_buffer.hpp"
#include <algorithm>
#include <cctype>

InputBuffer::InputBuffer()
{
    historyCount = 0;
}

void InputBuffer::setInput(const std::string& text)
{
    input = text;
    input.erase(input.begin(),
                std::find_if(input.begin(), input.end(),
                [](unsigned char ch)
                {
                    return !std::isspace(ch);
                }));
    input.erase(
        std::find_if(input.rbegin(), input.rend(),
        [](unsigned char ch)
        {
            return !std::isspace(ch);
        }).base(),
        input.end());

    if (!input.empty())
    {
        history.push_back(input);
        ++historyCount;
    }
}

std::string InputBuffer::getInput() const
{
    return input;
}

std::vector<std::string> InputBuffer::getHistory() const
{
    return history;
}

int InputBuffer::getHistoryCount() const
{
    return historyCount;
}