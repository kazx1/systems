
#include "utils.h"
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <sys/statvfs.h>
#include <vector>

#if defined(__APPLE__)
#include <sys/mount.h>
#endif

constexpr double warningPercent{ 90.0 };

struct Disk
{
    std::string device;     
    std::string mountPoint;
    double totalBytes{ 0 };
    double freeBytes{ 0 };

    double usedPercent() const
    {
        if (totalBytes == 0)
            return 0.0;
        return (totalBytes - freeBytes) / totalBytes * 100.0;
    }
};

std::vector<Disk> getMountedDisks()
{
    std::vector<Disk> disks;

#if defined(__linux__)
    for (const std::string& line : utils::splitLines(utils::readFile("/proc/mounts")))
    {
        std::istringstream stream{ line };
        Disk disk;
        stream >> disk.device >> disk.mountPoint;
        if (utils::startsWith(disk.device, "/dev/") && !utils::startsWith(disk.device, "/dev/loop"))
            disks.push_back(disk);
    }

#elif defined(__APPLE__)
    struct statfs* mounts{ nullptr };
    const int count{ getmntinfo(&mounts, MNT_NOWAIT) };
    for (int i{ 0 }; i < count; ++i)
    {
        Disk disk;
        disk.device = mounts[i].f_mntfromname;
        disk.mountPoint = mounts[i].f_mntonname;
        if (utils::startsWith(disk.device, "/dev/"))
            disks.push_back(disk);
    }
#endif

    return disks;
}

void readUsage(Disk& disk)
{
    struct statvfs stats{};
    if (statvfs(disk.mountPoint.c_str(), &stats) != 0)
        return;

    disk.totalBytes = static_cast<double>(stats.f_blocks) * stats.f_frsize;
    disk.freeBytes = static_cast<double>(stats.f_bavail) * stats.f_frsize;
}

int main()
{
    std::vector<Disk> disks{ getMountedDisks() };

    utils::printHeader("Mounted disks");
    int warnings{ 0 };

    for (Disk& disk : disks)
    {
        readUsage(disk);

        std::cout << std::left << std::setw(16) << disk.device << ' '
                  << std::setw(24) << disk.mountPoint << ' '
                  << std::setw(10) << utils::formatBytes(disk.totalBytes) << ' ' 
                  << std::fixed << std::setprecision(0) << disk.usedPercent() << "% used";

        if (disk.usedPercent() >= warningPercent)
        {
            std::cout << "  <-- almost full";
            ++warnings;
        }
        std::cout << '\n';
    }

    if (disks.empty())
        std::cout << "No disks found\n";

    std::cout << '\n' << warnings << " warning(s)\n";
    return 0;
}
