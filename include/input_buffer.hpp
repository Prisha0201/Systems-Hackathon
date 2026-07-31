#ifndef INPUT_BUFFER_HPP
#define INPUT_BUFFER_HPP

#include <string>
#include <vector>

class InputBuffer
{
private:
    std::string input;
    std::vector<std::string> history;
    int historyCount;

public:
    InputBuffer();
    void setInput(const std::string& text);
    std::string getInput() const;
    std::vector<std::string> getHistory() const;
    int getHistoryCount() const;
};

#endif 