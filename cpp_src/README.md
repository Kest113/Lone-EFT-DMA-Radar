# Lone EFT DMA Radar (C++23 Port)

This project has been rewritten in C++23 targeting Visual Studio 2022.

## Requirements

*   **Visual Studio 2022** (Desktop Development with C++ workload).
*   **DMA Hardware** (FPGA) and drivers installed.
*   **MemProcFS Libraries**: You must place `vmm.dll`, `leechcore.dll`, and `ftd3xx.dll` in the directory where the executable is built (e.g., `out/build/x64-Debug/`).

## Building

1.  Open the `cpp_src` folder in Visual Studio 2022.
    *   VS2022 handles CMake natively. It will detect `CMakeLists.txt`.
2.  Wait for CMake to configure. It will automatically download dependencies (ImGui, JSON).
3.  Select the **Lone-EFT-DMA-Radar-CPP.exe** target.
4.  Build (Ctrl+Shift+B).

## Running

1.  Ensure the required MemProcFS DLLs (`vmm.dll`, etc.) are in the output directory.
2.  Run the application.
3.  The Radar window should appear. It will attempt to connect to the DMA device.
    *   If no device is found, it will run in a limited mode (GUI only).

## Architecture

*   **UI**: Dear ImGui (Docking branch) + DirectX 11.
*   **Memory**: VMMDLL (MemProcFS) wrapper dynamically loaded.
*   **Logic**: Ported from C# structures to C++ classes.
