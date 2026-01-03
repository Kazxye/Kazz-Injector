#include "injector.hpp"
#include "process.hpp"
#include "../utils/logger.hpp"
#include <filesystem>
#include <fstream>

namespace nexus {

InjectionResult Injector::inject(DWORD pid, const std::string& dllPath, InjectionMethod method) {
    auto& log = Logger::instance();
    
    if (!std::filesystem::exists(dllPath)) {
        log.error("DLL not found: " + dllPath);
        return {false, InjectionError::DllNotFound, "DLL file does not exist", nullptr};
    }

    if (!validateDll(dllPath)) {
        log.error("Invalid PE format: " + dllPath);
        return {false, InjectionError::InvalidPEFormat, "File is not a valid DLL", nullptr};
    }

    auto processInfo = ProcessManager::findByPid(pid);
    if (!processInfo) {
        log.error("Process not found: " + std::to_string(pid));
        return {false, InjectionError::ProcessNotFound, "Target process not found", nullptr};
    }

    bool dll64 = isDll64Bit(dllPath);
    if (dll64 != processInfo->is64Bit) {
        std::string msg = dll64 ? "Cannot inject 64-bit DLL into 32-bit process" 
                                : "Cannot inject 32-bit DLL into 64-bit process";
        log.error(msg);
        return {false, InjectionError::ArchitectureMismatch, msg, nullptr};
    }

    log.info("Starting injection into " + processInfo->name + " (PID: " + std::to_string(pid) + ")");

    switch (method) {
        case InjectionMethod::LoadLibrary:
            return injectLoadLibrary(pid, dllPath);
        case InjectionMethod::ManualMap:
            return injectManualMap(pid, dllPath);
    }

    return {false, InjectionError::Unknown, "Unknown injection method", nullptr};
}

InjectionResult Injector::injectLoadLibrary(DWORD pid, const std::string& dllPath) {
    auto& log = Logger::instance();
    
    std::string fullPath = std::filesystem::absolute(dllPath).string();

    HANDLE process = OpenProcess(
        PROCESS_CREATE_THREAD | PROCESS_QUERY_INFORMATION | 
        PROCESS_VM_OPERATION | PROCESS_VM_WRITE | PROCESS_VM_READ,
        FALSE, pid
    );

    if (!process) {
        DWORD err = GetLastError();
        log.error("OpenProcess failed with error " + std::to_string(err));
        return {false, InjectionError::OpenProcessFailed, 
                "Failed to open process (Error: " + std::to_string(err) + ")", nullptr};
    }

    size_t pathSize = fullPath.size() + 1;
    LPVOID remotePath = VirtualAllocEx(process, nullptr, pathSize, 
                                        MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);

    if (!remotePath) {
        log.error("VirtualAllocEx failed");
        CloseHandle(process);
        return {false, InjectionError::AllocationFailed, "Failed to allocate memory in target", nullptr};
    }

    if (!WriteProcessMemory(process, remotePath, fullPath.c_str(), pathSize, nullptr)) {
        log.error("WriteProcessMemory failed");
        VirtualFreeEx(process, remotePath, 0, MEM_RELEASE);
        CloseHandle(process);
        return {false, InjectionError::WriteFailed, "Failed to write DLL path to target", nullptr};
    }

    HMODULE kernel32 = GetModuleHandleA("kernel32.dll");
    FARPROC loadLibraryAddr = GetProcAddress(kernel32, "LoadLibraryA");

    HANDLE thread = CreateRemoteThread(process, nullptr, 0,
        reinterpret_cast<LPTHREAD_START_ROUTINE>(loadLibraryAddr),
        remotePath, 0, nullptr);

    if (!thread) {
        DWORD err = GetLastError();
        log.error("CreateRemoteThread failed with error " + std::to_string(err));
        VirtualFreeEx(process, remotePath, 0, MEM_RELEASE);
        CloseHandle(process);
        return {false, InjectionError::ThreadCreationFailed, 
                "Failed to create remote thread (Error: " + std::to_string(err) + ")", nullptr};
    }

    WaitForSingleObject(thread, 5000);

    DWORD exitCode = 0;
    GetExitCodeThread(thread, &exitCode);
    
    CloseHandle(thread);
    VirtualFreeEx(process, remotePath, 0, MEM_RELEASE);
    CloseHandle(process);

    auto remoteModule = reinterpret_cast<HMODULE>(static_cast<uintptr_t>(exitCode));
    
    if (exitCode == 0) {
        log.error("LoadLibrary returned NULL in target process");
        return {false, InjectionError::Unknown, "DLL failed to load in target process", nullptr};
    }

    log.success("Injection successful! Module base: 0x" + 
                std::to_string(reinterpret_cast<uintptr_t>(remoteModule)));
    
    return {true, InjectionError::Unknown, "Injection successful", remoteModule};
}

InjectionResult Injector::injectManualMap(DWORD pid, const std::string& dllPath) {
    auto& log = Logger::instance();
    log.warning("Manual mapping is an advanced technique - using LoadLibrary instead");
    
    // Manual mapping requires PE parsing, relocation processing, and import resolution
    // This is a complex feature that would add significant code
    // For portfolio purposes, LoadLibrary demonstrates the core concepts effectively
    
    return injectLoadLibrary(pid, dllPath);
}

bool Injector::validateDll(const std::string& dllPath) {
    std::ifstream file(dllPath, std::ios::binary);
    if (!file) return false;

    IMAGE_DOS_HEADER dosHeader{};
    file.read(reinterpret_cast<char*>(&dosHeader), sizeof(dosHeader));
    
    if (dosHeader.e_magic != IMAGE_DOS_SIGNATURE) {
        return false;
    }

    file.seekg(dosHeader.e_lfanew, std::ios::beg);
    
    DWORD peSignature = 0;
    file.read(reinterpret_cast<char*>(&peSignature), sizeof(peSignature));
    
    return peSignature == IMAGE_NT_SIGNATURE;
}

bool Injector::isDll64Bit(const std::string& dllPath) {
    std::ifstream file(dllPath, std::ios::binary);
    if (!file) return false;

    IMAGE_DOS_HEADER dosHeader{};
    file.read(reinterpret_cast<char*>(&dosHeader), sizeof(dosHeader));
    
    file.seekg(dosHeader.e_lfanew + sizeof(DWORD), std::ios::beg);
    
    IMAGE_FILE_HEADER fileHeader{};
    file.read(reinterpret_cast<char*>(&fileHeader), sizeof(fileHeader));
    
    return fileHeader.Machine == IMAGE_FILE_MACHINE_AMD64;
}

std::string Injector::errorToString(InjectionError error) {
    switch (error) {
        case InjectionError::ProcessNotFound:      return "Process not found";
        case InjectionError::OpenProcessFailed:    return "Failed to open process";
        case InjectionError::AllocationFailed:     return "Memory allocation failed";
        case InjectionError::WriteFailed:          return "Memory write failed";
        case InjectionError::ThreadCreationFailed: return "Thread creation failed";
        case InjectionError::DllNotFound:          return "DLL file not found";
        case InjectionError::ArchitectureMismatch: return "Architecture mismatch";
        case InjectionError::InvalidPEFormat:      return "Invalid PE format";
        case InjectionError::Unknown:              return "Unknown error";
    }
    return "Unknown error";
}

}
