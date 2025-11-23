#pragma once
#include <Windows.h>
#include <string>
#include <vector>
#include <iostream>
#include <filesystem>
#include <functional>

// VMMDLL Types (Simplified subset for dynamic loading)
typedef unsigned __int64 QWORD;
typedef unsigned int DWORD;
typedef long BOOL;
typedef unsigned char BYTE;

#define VMMDLL_FLAG_NOCACHE 0x0001
#define VMMDLL_PID_PROCESS_WITH_KERNELMEMORY 0x80000000

struct VMMDLL_MAP_MODULEENTRY {
    DWORD dwVersion;
    QWORD vaBase;
    QWORD vaEntry;
    DWORD cbImageSize;
    BOOL  fWoW64;
    char  szName[32];
    char  szFullName[256];
    DWORD cSection;
    DWORD cEAT;
    DWORD cIAT;
};

// Function Pointers types
typedef HANDLE (*t_VMMDLL_Initialize)(int argc, LPSTR argv[]);
typedef void   (*t_VMMDLL_Close)(HANDLE hVMM);
typedef BOOL   (*t_VMMDLL_PidGetFromName)(HANDLE hVMM, LPSTR szProcName, DWORD *pdwPid);
typedef BOOL   (*t_VMMDLL_MemReadEx)(HANDLE hVMM, DWORD dwPid, QWORD qwA, PBYTE pb, DWORD cb, DWORD *pcbRead, QWORD flags);
typedef BOOL   (*t_VMMDLL_ProcessGetModuleBase)(HANDLE hVMM, DWORD dwPid, LPSTR szModuleName, VMMDLL_MAP_MODULEENTRY *pEntry);

class Memory {
private:
    HMODULE hLib = nullptr;
    HANDLE hVMM = nullptr;
    DWORD pid = 0;

    // Function Pointers
    t_VMMDLL_Initialize fnInitialize = nullptr;
    t_VMMDLL_Close fnClose = nullptr;
    t_VMMDLL_PidGetFromName fnPidGetFromName = nullptr;
    t_VMMDLL_MemReadEx fnMemReadEx = nullptr;
    t_VMMDLL_ProcessGetModuleBase fnProcessGetModuleBase = nullptr;

public:
    uint64_t unityBase = 0;
    uint64_t gom = 0;

    Memory();
    ~Memory();

    bool LoadDriver();
    bool Initialize();
    bool GetPid(const std::string& processName);
    bool GetModuleBase(const std::string& moduleName);

    template<typename T>
    T Read(uint64_t address, bool useCache = true) {
        T buffer;
        if (!ReadBuffer(address, &buffer, sizeof(T), useCache)) {
            return T{};
        }
        return buffer;
    }

    template<typename T>
    bool Read(uint64_t address, T& out, bool useCache = true) {
        return ReadBuffer(address, &out, sizeof(T), useCache);
    }

    bool ReadBuffer(uint64_t address, void* buffer, size_t size, bool useCache = true);
    uint64_t ReadPtr(uint64_t address);
    uint64_t ReadPtrChain(uint64_t base, const std::vector<uint32_t>& offsets);

    std::string ReadString(uint64_t address, size_t size);
    std::wstring ReadWString(uint64_t address, size_t size);
};
