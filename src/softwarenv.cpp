
#include "utils.h"
#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <string>
#include <sys/stat.h>
#include <vector>

namespace fs = std::filesystem;

std::string findInPath(const std::string& program)
{
    const char* pathVariable{ std::getenv("PATH") };
    if (pathVariable == nullptr)
        return "";

    std::string path{ pathVariable };
    std::size_t start{ 0 };
    while (start <= path.size())
    {
        std::size_t end{ path.find(':', start) };
        if (end == std::string::npos)
            end = path.size();

        const std::string folder{ path.substr(start, end - start) };
        if (!folder.empty())
        {
            const fs::path candidate{ fs::path{ folder } / program };
            std::error_code error;
            if (fs::is_regular_file(candidate, error))
                return candidate.string();
        }
        start = end + 1;
    }
    return "";
}

void printPackages()
{
    struct PackageManager
    {
        std::string name;
        std::string countCommand;
    };

    const std::vector<PackageManager> managers{
        { "dpkg", "dpkg-query -f '.\\n' -W 2>/dev/null | wc -l" },  
        { "pacman", "pacman -Q 2>/dev/null | wc -l" },              
        { "rpm", "rpm -qa 2>/dev/null | wc -l" },                   
        { "brew", "brew list 2>/dev/null | wc -l" },                
    };

    utils::printHeader("Packages");
    for (const PackageManager& manager : managers)
    {
        if (findInPath(manager.name).empty())
            continue;

        const std::string count{ utils::trim(utils::runCommand(manager.countCommand)) };
        if (count == "0")
            continue;
        std::cout << manager.name << ": " << count << " installed\n";
    }
}

void printTools(const std::string& title, const std::vector<std::string>& programs)
{
    utils::printHeader(title);
    for (const std::string& program : programs)
    {
        const std::string location{ findInPath(program) };
        std::cout << program << ": " << (location.empty() ? "not found" : location) << '\n';
    }
}

void printSuidPrograms()
{
    const std::vector<std::string> folders{ "/bin", "/sbin", "/usr/bin", "/usr/sbin", "/usr/local/bin" };

    utils::printHeader("SUID programs");
    int found{ 0 };
    std::vector<fs::path> visited;
    for (const std::string& folder : folders)
    {
        std::error_code error;
        const fs::path realFolder{ fs::canonical(folder, error) };
        if (error || std::find(visited.begin(), visited.end(), realFolder) != visited.end())
            continue;
        visited.push_back(realFolder);

        for (const auto& entry : fs::directory_iterator{ folder, error })
        {
            struct stat info{};
            if (lstat(entry.path().c_str(), &info) == 0 && S_ISREG(info.st_mode) && (info.st_mode & S_ISUID))
            {
                std::cout << entry.path().string() << '\n';
                ++found;
            }
        }
    }
    std::cout << found << " found\n";
}

int main()
{
    printPackages();
    printTools("Compilers", { "gcc", "g++", "clang", "clang++" });
    printTools("Interpreters", { "python3", "perl", "ruby", "node", "php" });
    printSuidPrograms();

    utils::printHeader("Shell");
    const char* shell{ std::getenv("SHELL") };
    std::cout << (shell ? shell : "unknown") << '\n';

    return 0;
}
