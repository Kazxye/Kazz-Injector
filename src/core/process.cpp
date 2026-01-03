#include "process.hpp"
#include <TlHelp32.h>
#include <Psapi.h>
#include <algorithm>

namespace nexus {

std::vector<ProcessInfo> ProcessManager::enumerate() {
    std::vector<ProcessInfo> processes;
    
    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snapshot == INVALID_HANDLE_VALUE) {
        return processes;
    }

    PROCESSENTRY32W entry{};
    entry.dwSize = sizeof(entry);

    if (Process32FirstW(snapshot, &entry)) {
        do {
            if (entry.th32ProcessID == 0) continue;

            ProcessInfo info{};
            info.pid = entry.th32ProcessID;
            
            int size = WideCharToMultiByte(CP_UTF8, 0, entry.szExeFile, -1, nullptr, 0, nullptr, nullptr);
            if (size > 0) {
                info.name.resize(size - 1);
                WideCharToMultiByte(CP_UTF8, 0, entry.szExeFile, -1, info.name.data(), size, nullptr, nullptr);
            }
            
            info.path = getProcessPath(entry.th32ProcessID);
            info.is64Bit = checkProcess64Bit(entry.th32ProcessID);
            
            processes.push_back(std::move(info));
        } while (Process32NextW(snapshot, &entry));
    }

    CloseHandle(snapshot);
    
    std::ranges::sort(processes, [](const auto& a, const auto& b) {
        return a.name < b.name;
    });

    return processes;
}

std::optional<ProcessInfo> ProcessManager::findByPid(DWORD pid) {
    auto processes = enumerate();
    auto it = std::ranges::find_if(processes, [pid](const auto& p) {
        return p.pid == pid;
    });
    
    if (it != processes.end()) {
        return *it;
    }
    return std::nullopt;
}

std::optional<ProcessInfo> ProcessManager::findByName(const std::string& name) {
    auto processes = enumerate();
    auto it = std::ranges::find_if(processes, [&name](const auto& p) {
        return p.name == name;
    });
    
    if (it != processes.end()) {
        return *it;
    }
    return std::nullopt;
}

std::string ProcessManager::getProcessPath(DWORD pid) {
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process) {
        return {};
    }

    wchar_t path[MAX_PATH]{};
    DWORD size = MAX_PATH;
    
    std::string result;
    if (QueryFullProcessImageNameW(process, 0, path, &size)) {
        int utf8Size = WideCharToMultiByte(CP_UTF8, 0, path, -1, nullptr, 0, nullptr, nullptr);
        if (utf8Size > 0) {
            result.resize(utf8Size - 1);
            WideCharToMultiByte(CP_UTF8, 0, path, -1, result.data(), utf8Size, nullptr, nullptr);
        }
    }

    CloseHandle(process);
    return result;
}

bool ProcessManager::checkProcess64Bit(DWORD pid) {
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process) {
        return true;
    }

    BOOL isWow64 = FALSE;
    IsWow64Process(process, &isWow64);
    CloseHandle(process);
    
    return !isWow64;
}

bool ProcessManager::isProcess64Bit(HANDLE process) {
    BOOL isWow64 = FALSE;
    IsWow64Process(process, &isWow64);
    return !isWow64;
}

bool ProcessManager::isRunningAsAdmin() {
    BOOL isAdmin = FALSE;
    PSID adminGroup = nullptr;
    
    SID_IDENTIFIER_AUTHORITY ntAuthority = SECURITY_NT_AUTHORITY;
    if (AllocateAndInitializeSid(&ntAuthority, 2, SECURITY_BUILTIN_DOMAIN_RID,
        DOMAIN_ALIAS_RID_ADMINS, 0, 0, 0, 0, 0, 0, &adminGroup)) {
        CheckTokenMembership(nullptr, adminGroup, &isAdmin);
        FreeSid(adminGroup);
    }
    
    return isAdmin != FALSE;
}

}
