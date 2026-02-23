#include <stdio.h>
#include <windows.h>
#include <stdbool.h>
#include "memory_utils.h"
#include "ui_utils.h" 

#define mainAddresM 0x091A6DC0
#define mainAddresH 0x0917AB28
#define mainAddresf 0x09184FF0
#define offsetsMun {0x50, 0xA0, 0x18, 0x80}
#define offsetsHealth {0x70, 0x628}
#define offsetsKnife {0xD50, 0x660}

int main() {
    hideCursor(); 

    int mun = 12;            
    int maxHealth = 1200; 
    int maxKnife = 1000;
    
    DWORD_PTR mainOffsetMun = mainAddresM;
    DWORD_PTR mainOffsetHealth = mainAddresH;
    DWORD_PTR mainOffsetKnife = mainAddresf;
    
    DWORD_PTR offsetsM[] = offsetsMun; 
    int numOffsetsM = sizeof(offsetsM) / sizeof(offsetsM[0]);
    
    DWORD_PTR offsetsH[] = offsetsHealth; 
    int numOffsetsH = sizeof(offsetsH) / sizeof(offsetsH[0]);

    DWORD_PTR offsetsK[] = offsetsKnife; 
    int numOffsetsK = sizeof(offsetsK) / sizeof(offsetsK[0]);

    bool munActive = false;
    bool healthActive = false;
    bool knifeActive = false;
    bool rodando = true;

    while(rodando) {
        system("cls");
        printf("Aguardando o Resident Evil 2 abrir...\n");

        DWORD processId = 0;
        
        while ((processId = GetProcessIdByName("re2.exe")) == 0) {
            if (GetAsyncKeyState(VK_F3) & 0x8000) return 0; 
            Sleep(1000); 
        }

        HANDLE hProcess = OpenProcess(PROCESS_ALL_ACCESS, FALSE, processId);
        if (!hProcess) continue; 

        drawPanel();
        goTo(17, 8); 
        printf("[ CONECTADO PID: %lu ]", processId);

        while(true) {
            DWORD exitCode;
            GetExitCodeProcess(hProcess, &exitCode);
            if (exitCode != STILL_ACTIVE) {
                CloseHandle(hProcess);
                break; 
            }

            if (GetAsyncKeyState(VK_F1) & 0x8000) {
                munActive = !munActive;
                goTo(30, 3); 
                if (munActive) {
                    Beep(750, 300);
                    printf("[ LIGADA    ]");
                } else {
                    Beep(400, 300);
                    printf("[ DESLIGADA ]");
                }
                Sleep(300);
            }

            if (GetAsyncKeyState(VK_F2) & 0x8000) {
                healthActive = !healthActive;
                goTo(30, 4); 
                if (healthActive) {
                    Beep(750, 300);
                    printf("[ LIGADA    ]");    
                } else {
                    Beep(400, 300);
                    printf("[ DESLIGADA ]");
                }
                Sleep(300);
            }

            if (GetAsyncKeyState(VK_F3) & 0x8000) {
                knifeActive = !knifeActive;
                goTo(30, 5); 
                if (knifeActive) {
                    Beep(750, 300);
                    printf("[ LIGADA    ]");    
                } else {
                    Beep(400, 300);
                    printf("[ DESLIGADA ]");
                }
                Sleep(300);
            }

            if (GetAsyncKeyState(VK_F4) & 0x8000) {
                Beep(300, 500);
                rodando = false; 
                break; 
            }

            if (munActive) writeMemory(hProcess, mainOffsetMun, offsetsM, numOffsetsM, mun);
            if (healthActive) writeMemory(hProcess, mainOffsetHealth, offsetsH, numOffsetsH, maxHealth);
            if (knifeActive) writeMemory(hProcess, mainOffsetKnife, offsetsK, numOffsetsK, maxKnife);

            Sleep(10);
        }
    }
    
    goTo(0, 10); 
    printf("Cheat encerrado com sucesso.\n");
    return 0;
}