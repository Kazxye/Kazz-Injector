#pragma once

#include <Windows.h>
#include <string>
#include <expected>

namespace nexus {

enum class InjectionMethod {
    LoadLibrary,
    ManualMap
};

enum class InjectionError {
    ProcessNotFound,
    OpenProcessFailed,
    AllocationFailed,
    WriteFailed,
    ThreadCreationFailed,
    DllNotFound,
    ArchitectureMismatch,
    InvalidPEFormat,
    Unknown
};

struct InjectionResult {
    bool success;
    InjectionError error;
    std::string message;
    HMODULE remoteModule;
};

class Injector {
public:
    static InjectionResult inject(DWORD pid, const std::string& dllPath, InjectionMethod method);
    static std::string errorToString(InjectionError error);
    static bool validateDll(const std::string& dllPath);
    static bool isDll64Bit(const std::string& dllPath);

private:
    static InjectionResult injectLoadLibrary(DWORD pid, const std::string& dllPath);
    static InjectionResult injectManualMap(DWORD pid, const std::string& dllPath);
};

}
