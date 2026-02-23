#ifndef MEMORY_UTILS_H
#define MEMORY_UTILS_H

#include <windows.h>
#include <stdbool.h>
#include <tlhelp32.h>


DWORD_PTR baseModule(HANDLE hProcess);
DWORD_PTR pointerDinamic(HANDLE hProcess, DWORD_PTR baseAddress, DWORD_PTR offsets[], int numOffsets);
bool writeMemory(HANDLE hProcess, DWORD_PTR mainOffset, DWORD_PTR offsets[], int numOffsets, int newValue);
DWORD GetProcessIdByName(const char* processName);


#endif // MEMORY_UTILS_H
