
#include "utils.h"
#include <array>
#include <cstdio>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

namespace utils {

std::string readFile(const std::string& path)
{
    std::ifstream file{ path };
    if (!file)
        return "";

    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

std::string runCommand(const std::string& command)
{
    std::string output;
    FILE* pipe{ popen(command.c_str(), "r") };
    if (!pipe)
        return "";

    std::array<char, 256> buffer{};
    while (fgets(buffer.data(), static_cast<int>(buffer.size()), pipe))
        output += buffer.data();

    pclose(pipe);
    return output;
}

std::string trim(const std::string& text)
{
    const std::string whitespace{ " \t\n\r" };
    const auto first{ text.find_first_not_of(whitespace) };
    if (first == std::string::npos)
        return "";

    const auto last{ text.find_last_not_of(whitespace) };
    return text.substr(first, last - first + 1);
}

std::vector<std::string> splitLines(const std::string& text)
{
    std::vector<std::string> lines;
    std::istringstream stream{ text };
    std::string line;
    while (std::getline(stream, line))
        lines.push_back(line);
    return lines;
}

bool startsWith(const std::string& text, const std::string& prefix)
{
    return text.rfind(prefix, 0) == 0;
}

std::string formatBytes(double bytes)
{
    const std::array<const char*, 5> units{ "B", "KB", "MB", "GB", "TB" };
    std::size_t unit{ 0 };
    while (bytes >= 1024.0 && unit < units.size() - 1)
    {
        bytes /= 1024.0;
        ++unit;
    }

    std::ostringstream out;
    out << std::fixed << std::setprecision(1) << bytes << ' ' << units[unit];
    return out.str();
}

void printHeader(const std::string& title)
{
    std::cout << "\n== " << title << " ==\n";
}

} // namespace utils
