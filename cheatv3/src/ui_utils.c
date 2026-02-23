#include "ui_utils.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>

void goTo(int x, int y) {
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void hideCursor() {
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;
    info.bVisible = FALSE;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);
}

void drawPanel() {
    system("cls"); // Limpa a tela
    printf("==========================================\n");
    printf("    RESIDENT EVIL 2 REMAKE - CHEAT        \n");
    printf("==========================================\n");
    printf("    [F1] - Municao Infinita : \n");
    printf("    [F2] - Vida Infinita    : \n");
    printf("    [F3] - Faca infinita    : \n");
    printf("    [F4] - Sair                           \n");
    printf("==========================================\n");
    printf(" Status do Jogo: \n");
    printf("==========================================\n");
}