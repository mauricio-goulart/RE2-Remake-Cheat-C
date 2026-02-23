#include "memory_utils.h"
#include <stdio.h>
#include <psapi.h>
#include <tlhelp32.h>


DWORD_PTR baseModule(HANDLE hProcess)
{
    HMODULE hModule;
    DWORD trash;

    if(EnumProcessModules(hProcess, &hModule, sizeof(hModule), &trash))
    {
        MODULEINFO moduleInfo;
        if(GetModuleInformation(hProcess, hModule, &moduleInfo, sizeof(moduleInfo)))
        {
            return (DWORD_PTR)moduleInfo.lpBaseOfDll;
        }

    }
    return 0;
}

DWORD_PTR pointerDinamic(HANDLE hProcess, DWORD_PTR baseAddres, DWORD_PTR offsets[], int numOffsets)
{
    DWORD_PTR currentAddress = baseAddres;
    for (int i = 0; i < numOffsets; i++)
    {

        DWORD_PTR targetAddress = currentAddress + offsets[i];
        if (i < numOffsets - 1)
        {
            if (!ReadProcessMemory(hProcess, (LPCVOID)targetAddress, &currentAddress, sizeof(currentAddress), NULL))
            {
                return 0;
            }
            
        }
        else
        {
            currentAddress = targetAddress;
        }

    }
    return currentAddress;
}

bool writeMemory(HANDLE hProcess, DWORD_PTR baseAddress, DWORD_PTR offsets[], int numOffsets, int newValue)
{
    DWORD_PTR memoryBase = baseModule(hProcess);
    if (!memoryBase) return false;

    DWORD_PTR pointerBase = memoryBase + baseAddress;
    DWORD_PTR currentAddress = pointerBase;
    if (!ReadProcessMemory(hProcess, (LPCVOID)pointerBase, &currentAddress, sizeof(currentAddress), NULL)) return false;
    
    DWORD_PTR finalAddress = pointerDinamic(hProcess, currentAddress, offsets, numOffsets);
    if (finalAddress == 0) return false;

    if (WriteProcessMemory(hProcess, (LPVOID)finalAddress, &newValue, sizeof(newValue), NULL)) return true;

    return false;
    
}

DWORD GetProcessIdByName(const char* processName)
{
    DWORD pid = 0;

    HANDLE hSnap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    
    if (hSnap != INVALID_HANDLE_VALUE)
    {
        PROCESSENTRY32 pe32;
        pe32.dwSize = sizeof(pe32);
        
        if (Process32First(hSnap, &pe32))
        {
            do
            {
                if (_stricmp(pe32.szExeFile, processName) == 0)
                {
                    pid = pe32.th32ProcessID; 
                    break; 
                }
            } while (Process32Next(hSnap, &pe32));
        }
        CloseHandle(hSnap); 
    }
    return pid;
}