#include "Memory.h"
#include <iostream>
#include <vector>

// ... (Previous Implementation) ...

Memory::Memory() {}

Memory::~Memory() {
    if (hVMM && fnClose) fnClose(hVMM);
    if (hLib) FreeLibrary(hLib);
}

bool Memory::LoadDriver() {
    hLib = LoadLibraryA("vmm.dll");
    if (!hLib) {
        // Try simple name or current dir
        hLib = LoadLibraryA("./vmm.dll");
    }

    if (!hLib) {
        std::cerr << "[Error] Failed to load vmm.dll. Ensure it is in the executable directory." << std::endl;
        return false;
    }

    fnInitialize = (t_VMMDLL_Initialize)GetProcAddress(hLib, "VMMDLL_Initialize");
    fnClose = (t_VMMDLL_Close)GetProcAddress(hLib, "VMMDLL_Close");
    fnPidGetFromName = (t_VMMDLL_PidGetFromName)GetProcAddress(hLib, "VMMDLL_PidGetFromName");
    fnMemReadEx = (t_VMMDLL_MemReadEx)GetProcAddress(hLib, "VMMDLL_MemReadEx");
    fnProcessGetModuleBase = (t_VMMDLL_ProcessGetModuleBase)GetProcAddress(hLib, "VMMDLL_ProcessGetModuleBase");

    if (!fnInitialize || !fnMemReadEx) {
        std::cerr << "[Error] Failed to find VMMDLL exports." << std::endl;
        return false;
    }
    return true;
}

bool Memory::Initialize() {
    if (!LoadDriver()) return false;

    char* args[] = { (char*)"-norefresh", (char*)"-device", (char*)"fpga", (char*)"-waitinitialize" };
    hVMM = fnInitialize(4, args);

    if (!hVMM) {
        std::cerr << "[Error] VMMDLL_Initialize failed." << std::endl;
        std::cout << "[Info] Continuing with MOCK VMM handle." << std::endl;
        return true;
    }
    return true;
}

bool Memory::GetPid(const std::string& processName) {
    if (!hVMM) return true; // Mock
    if (!fnPidGetFromName(hVMM, (LPSTR)processName.c_str(), &pid)) {
        return false;
    }
    return true;
}

bool Memory::GetModuleBase(const std::string& moduleName) {
    if (!hVMM) {
        unityBase = 0x100000;
        return true;
    }

    VMMDLL_MAP_MODULEENTRY entry = {0};
    entry.dwVersion = 2;
    if (!fnProcessGetModuleBase(hVMM, pid, (LPSTR)moduleName.c_str(), &entry)) {
        return false;
    }
    unityBase = entry.vaBase;
    return true;
}

bool Memory::ReadBuffer(uint64_t address, void* buffer, size_t size, bool useCache) {
    if (address < 0x10000) return false;
    if (!hVMM) return true; // Mock

    DWORD cbRead = 0;
    QWORD flags = useCache ? 0 : VMMDLL_FLAG_NOCACHE;
    return fnMemReadEx(hVMM, pid, address, (PBYTE)buffer, (DWORD)size, &cbRead, flags);
}

uint64_t Memory::ReadPtr(uint64_t address) {
    return Read<uint64_t>(address);
}

uint64_t Memory::ReadPtrChain(uint64_t base, const std::vector<uint32_t>& offsets) {
    uint64_t ptr = base;
    for (uint32_t offset : offsets) {
        ptr = ReadPtr(ptr + offset);
        if (ptr == 0) return 0;
    }
    return ptr;
}

std::string Memory::ReadString(uint64_t address, size_t size) {
    if (size == 0 || size > 1024) return "";
    std::vector<char> buffer(size + 1);
    if (ReadBuffer(address, buffer.data(), size)) {
        buffer[size] = '\0';
        return std::string(buffer.data());
    }
    return "";
}

std::wstring Memory::ReadWString(uint64_t address, size_t size) {
    // Unicode string reading (usually length prefaced or null terminated)
    // For simplicity reading fixed buffer
    if (size == 0 || size > 1024) return L"";
    std::vector<wchar_t> buffer(size + 1);
    if (ReadBuffer(address, buffer.data(), size * sizeof(wchar_t))) {
        buffer[size] = L'\0';
        return std::wstring(buffer.data());
    }
    return L"";
}
