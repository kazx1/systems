
#include "utils.h"
#include <algorithm>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

struct Process
{
    int pid{};
    std::string user;
    std::string command;
};

std::vector<Process> getProcesses()
{
    std::vector<Process> processes;
    for (const std::string& line : utils::splitLines(utils::runCommand("ps -axo pid=,user=,args=")))
    {
        std::istringstream stream{ line };
        Process process;
        if (!(stream >> process.pid >> process.user))
            continue;

        std::getline(stream, process.command);
        process.command = utils::trim(process.command);
        processes.push_back(process);
    }
    return processes;
}

bool isSuspicious(const Process& process)
{
    const std::vector<std::string> tempFolders{
        "/tmp/", "/var/tmp/", "/dev/shm/", "/private/tmp/",
    };

    for (const std::string& folder : tempFolders)
    {
        if (utils::startsWith(process.command, folder))
            return true;
    }
    return false;
}

void printProcess(const Process& process)
{
    std::cout << process.pid << "\t" << process.user << "\t" << process.command << '\n';
}

int main(int argc, char* argv[])
{
    const bool showAll{ argc > 1 && std::string{ argv[1] } == "--all" };

    std::vector<Process> processes{ getProcesses() };
    std::sort(processes.begin(), processes.end(),
              [](const Process& a, const Process& b) { return a.pid < b.pid; });

    std::map<std::string, int> perUser;
    for (const Process& process : processes)
        ++perUser[process.user];

    utils::printHeader("Summary");
    std::cout << "Total processes: " << processes.size() << '\n';
    for (const auto& [user, count] : perUser)
        std::cout << "  " << user << ": " << count << '\n';

    utils::printHeader("Suspicious (running from a temp folder)");
    int found{ 0 };
    for (const Process& process : processes)
    {
        if (isSuspicious(process))
        {
            printProcess(process);
            ++found;
        }
    }
    if (found == 0)
        std::cout << "None found\n";

    if (showAll)
    {
        utils::printHeader("All processes");
        for (const Process& process : processes)
            printProcess(process);
    }

    return 0;
}
