#pragma once
#include <format>
#include <string>
#include <utility>
#include <vector>

struct RecordedFrame
{
    float deltaTime;
    std::vector<std::pair<int, int>> inputs;
    
    std::string toString()
    {
        std::string result;
        result += std::to_string(deltaTime);
        for (std::pair<int, int>& input : inputs)
            result += std::format(" {} {}", input.first, input.second);
    
        return result;
    }
};
