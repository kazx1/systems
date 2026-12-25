
#include "utils.h"
#include <iostream>
#include <map>
#include <string>
#include <sys/utsname.h>

struct OsInfo
{
    std::string name{ "Unknown" };
    std::string version{ "Unknown" };
};

std::map<std::string, std::string> parseOsRelease(const std::string& text)
{
    std::map<std::string, std::string> values;

    for (const std::string& line : utils::splitLines(text))
    {
        const auto equals{ line.find('=') };
        if (line.empty() || line[0] == '#' || equals == std::string::npos)
            continue;

        std::string key{ line.substr(0, equals) };
        std::string value{ line.substr(equals + 1) };

        if (value.size() >= 2 && (value.front() == '"' || value.front() == '\''))
            value = value.substr(1, value.size() - 2);

        values[key] = value;
    }
    return values;
}

OsInfo getOsInfo()
{
    OsInfo info;

#if defined(__linux__)
    auto values{ parseOsRelease(utils::readFile("/etc/os-release")) };
    if (values.count("PRETTY_NAME"))
        info.name = values["PRETTY_NAME"];
    else if (values.count("NAME"))
        info.name = values["NAME"];
    if (values.count("VERSION_ID"))
        info.version = values["VERSION_ID"];

#elif defined(__APPLE__)
    info.name = utils::trim(utils::runCommand("sw_vers -productName"));
    info.version = utils::trim(utils::runCommand("sw_vers -productVersion"));
#endif

    return info;
}

int main()
{
    const OsInfo os{ getOsInfo() };

    utsname kernel{};
    uname(&kernel);

    std::cout << "OS:       " << os.name << '\n';
    std::cout << "Version:  " << os.version << '\n';
    std::cout << "Kernel:   " << kernel.sysname << ' ' << kernel.release << '\n';
    std::cout << "Arch:     " << kernel.machine << '\n';

    return 0;
}
