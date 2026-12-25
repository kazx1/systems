
#include "utils.h"
#include <arpa/inet.h>
#include <ifaddrs.h>
#include <iostream>
#include <netinet/in.h>
#include <string>
#include <unistd.h>

struct CpuInfo
{
    std::string model{ "Unknown" };
    int cores{ 0 };
};

struct MemoryInfo
{
    double totalBytes{ 0 };
    double availableBytes{ 0 };
};

double readMeminfoValue(const std::string& meminfo, const std::string& key)
{
    for (const std::string& line : utils::splitLines(meminfo))
    {
        if (utils::startsWith(line, key + ":"))
        {
            const std::string number{ utils::trim(line.substr(key.size() + 1)) };
            return std::stod(number) * 1024.0; // the file uses kB
        }
    }
    return 0.0;
}

CpuInfo getCpuInfo()
{
    CpuInfo cpu;

#if defined(__linux__)
    for (const std::string& line : utils::splitLines(utils::readFile("/proc/cpuinfo")))
    {
        if (utils::startsWith(line, "model name") && cpu.model == "Unknown")
            cpu.model = utils::trim(line.substr(line.find(':') + 1));
        if (utils::startsWith(line, "processor"))
            ++cpu.cores;
    }

#elif defined(__APPLE__)
    cpu.model = utils::trim(utils::runCommand("sysctl -n machdep.cpu.brand_string"));
    cpu.cores = std::stoi(utils::runCommand("sysctl -n hw.ncpu"));
#endif

    return cpu;
}

MemoryInfo getMemoryInfo()
{
    MemoryInfo memory;

#if defined(__linux__)
    const std::string meminfo{ utils::readFile("/proc/meminfo") };
    memory.totalBytes = readMeminfoValue(meminfo, "MemTotal");
    memory.availableBytes = readMeminfoValue(meminfo, "MemAvailable");

#elif defined(__APPLE__)
    memory.totalBytes = std::stod(utils::runCommand("sysctl -n hw.memsize"));
    const double pageSize{ std::stod(utils::runCommand("sysctl -n hw.pagesize")) };
    const std::string freePages{ utils::runCommand(
        "vm_stat | awk '/Pages free/ {print $3}' | tr -d '.'") };
    if (!utils::trim(freePages).empty())
        memory.availableBytes = std::stod(freePages) * pageSize;
#endif

    return memory;
}

void printNetwork()
{
    ifaddrs* list{ nullptr };
    if (getifaddrs(&list) != 0)
    {
        std::cout << "Could not read network interfaces\n";
        return;
    }

    for (ifaddrs* entry{ list }; entry != nullptr; entry = entry->ifa_next)
    {
        if (entry->ifa_addr == nullptr || entry->ifa_addr->sa_family != AF_INET)
            continue;

        char ip[INET_ADDRSTRLEN]{};
        auto* address{ reinterpret_cast<sockaddr_in*>(entry->ifa_addr) };
        inet_ntop(AF_INET, &address->sin_addr, ip, sizeof(ip));
        std::cout << entry->ifa_name << "\t" << ip << '\n';
    }

    freeifaddrs(list);
}

int main()
{
    char hostname[256]{};
    gethostname(hostname, sizeof(hostname) - 1);

    utils::printHeader("Host");
    std::cout << "Hostname: " << hostname << '\n';

    const CpuInfo cpu{ getCpuInfo() };
    utils::printHeader("CPU");
    std::cout << "Model: " << cpu.model << '\n';
    std::cout << "Cores: " << cpu.cores << '\n';

    const MemoryInfo memory{ getMemoryInfo() };
    utils::printHeader("Memory");
    std::cout << "Total:     " << utils::formatBytes(memory.totalBytes) << '\n';
    std::cout << "Available: " << utils::formatBytes(memory.availableBytes) << '\n';

    utils::printHeader("Network (IPv4)");
    printNetwork();

    return 0;
}
