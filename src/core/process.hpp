#pragma once

#include <Windows.h>
#include <string>
#include <vector>
#include <optional>

namespace nexus {

struct ProcessInfo {
    DWORD pid;
    std::string name;
    std::string path;
    bool is64Bit;
};

class ProcessManager {
public:
    static std::vector<ProcessInfo> enumerate();
    static std::optional<ProcessInfo> findByPid(DWORD pid);
    static std::optional<ProcessInfo> findByName(const std::string& name);
    static bool isProcess64Bit(HANDLE process);
    static bool isRunningAsAdmin();

private:
    static std::string getProcessPath(DWORD pid);
    static bool checkProcess64Bit(DWORD pid);
};

}
