
#pragma once
#include <string>
#include <vector>

namespace utils {

std::string readFile(const std::string& path);
std::string runCommand(const std::string& command);
std::string trim(const std::string& text);
std::vector<std::string> splitLines(const std::string& text);
bool startsWith(const std::string& text, const std::string& prefix);

std::string formatBytes(double bytes);
void printHeader(const std::string& title);

}
