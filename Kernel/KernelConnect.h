#pragma once
#include <Windows.h>
#include <TlHelp32.h>
#include <iostream>
#include "Kernel.h"

namespace Kernel {

    inline HANDLE g_driverHandle = INVALID_HANDLE_VALUE; // هذا مسموح لأنه خاص بالاتصال بالدرايفر فقط

    inline bool ConnectToDriver() {
        g_driverHandle = CreateFileW(L"\\\\.\\qeff324",
            GENERIC_READ | GENERIC_WRITE,
            0, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);

        if (g_driverHandle == INVALID_HANDLE_VALUE) {
            std::cerr << "[ERROR] Failed to open handle to driver! Error: " << GetLastError() << std::endl;
            return false;
        }
        return true;
    }

    inline void DisconnectDriver() {
        if (g_driverHandle != INVALID_HANDLE_VALUE) {
            CloseHandle(g_driverHandle);
            g_driverHandle = INVALID_HANDLE_VALUE;
        }
    }

    inline DWORD GetProcessPID(const char* processName) {
        DWORD pid = 0;
        HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
        if (snapshot == INVALID_HANDLE_VALUE)
            return 0;

        PROCESSENTRY32 pe{};
        pe.dwSize = sizeof(PROCESSENTRY32);

        if (Process32First(snapshot, &pe)) {
            do {
                if (_stricmp(pe.szExeFile, processName) == 0) {
                    pid = pe.th32ProcessID;
                    break;
                }
            } while (Process32Next(snapshot, &pe));
        }

        CloseHandle(snapshot);
        return pid;
    }
}