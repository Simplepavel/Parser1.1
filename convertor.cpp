#include <iostream>
#include <cstdlib>
#include <filesystem>
#include <string>
#include "convertor.hpp"

bool convert_to_mp4(const std::string &input, const std::string &output)
{
    if (!std::filesystem::exists(input))
    {
        return false;
    }
    if (std::filesystem::path(input).extension() == ".mp4")
    {
        return false;
    }

    std::string command = "ffmpeg -i " + input + " -codec copy -loglevel quiet -y -f mp4 " + output;

    int result = std::system(command.c_str());
    if (result == 0)
    {
        std::filesystem::remove(input);
    }
    return result == 0;
}