# 🧟‍♂️ Resident Evil 2 Remake - C External Trainer

![C](https://img.shields.io/badge/c-%2300599C.svg?style=for-the-badge&logo=c&logoColor=white)
![Windows](https://img.shields.io/badge/Windows-0078D6?style=for-the-badge&logo=windows&logoColor=white)
![Reverse Engineering](https://img.shields.io/badge/Reverse_Engineering-Memory_Manipulation-blue?style=for-the-badge)

## 📌 Visão Geral

Este projeto é um **External Trainer** (modificador de memória externo) desenvolvido em **C puro** para o jogo *Resident Evil 2 Remake* (PC). O objetivo deste projeto é demonstrar a aplicação prática de conceitos de engenharia reversa e manipulação de memória em processos do Windows, utilizando a API nativa do sistema operacional.

Diferente de uma DLL injetada, esta aplicação roda como um processo independente e utiliza funções como `ReadProcessMemory` e `WriteProcessMemory` para ler e alterar o estado do jogo em tempo real.

## ⚙️ Funcionalidades (Features)

O trainer possui uma interface de console em modo texto e suporta as seguintes modificações em tempo real:

* **[F1] Munição Infinita:** Trava o valor da munição do carregador atual.
* **[F2] Vida Infinita:** Mantém os Health Points (HP) do personagem no valor máximo (1200).
* **[F3] Durabilidade da Faca Infinita:** Impede que a faca quebre durante o uso.
* **[F4] Sair:** Encerra o trainer com segurança.

## 🛠️ Arquitetura Técnica

O projeto foi estruturado para ser modular e utiliza as seguintes técnicas:

* **Busca de Processos:** Utiliza `CreateToolhelp32Snapshot` para procurar ativamente pelo processo `re2.exe` em execução.
* **Leitura de Ponteiros Multinível (Pointer Chains):** A função `pointerDinamic` foi implementada para resolver cadeias de ponteiros dinâmicos. Como os endereços de memória dos jogos modernos mudam a cada execução (ASLR), o código lê o endereço base do módulo e soma os offsets sequencialmente para encontrar o endereço final correto do valor (Vida, Munição, etc.).
* **Manipulação de Memória:** O loop principal monitora o estado das *hotkeys* (via `GetAsyncKeyState`) e, se ativadas, escreve continuamente os valores desejados nos endereços calculados usando `WriteProcessMemory`.
* **Interface de Console Interativa:** Utiliza funções da API do Windows (`SetConsoleCursorPosition`, `SetConsoleCursorInfo`) para desenhar um painel estático no console que atualiza o status de cada funcionalidade (LIGADA/DESLIGADA) sem limpar a tela inteira (evitando *flickering*).

## 📁 Estrutura do Código

* `main.c`: Contém o loop principal, lógica de interface (UI) e controle de ativação via teclado.
* `memory_utils.h` / `memory_utils.c`: Funções responsáveis pela interação com a memória do Windows (`GetProcessIdByName`, `baseModule`, `pointerDinamic`, `writeMemory`).
* `ui_utils.h` / `ui_utils.c`: Funções para manipulação do cursor e desenho do painel no console (`goTo`, `hideCursor`, `drawPanel`).

## 🚀 Como Compilar e Usar

1.  Compile os arquivos `.c` utilizando um compilador C para Windows (como GCC/MinGW ou MSVC).
    * *Exemplo usando GCC:* `gcc main.c memory_utils.c ui_utils.c -o RE2_Trainer.exe -lpsapi`
2.  Abra o jogo *Resident Evil 2 Remake*.
3.  Execute o `RE2_Trainer.exe` (pode ser necessário executar como Administrador para que a função `OpenProcess` tenha os privilégios adequados).
4.  Aguarde o status mudar para `[ CONECTADO PID: XXXX ]`.
5.  Use as teclas F1, F2 e F3 para ativar/desativar as funcionalidades.

## ⚠️ Aviso Legal e Ético

Este projeto foi criado estritamente para fins **Educacionais e de Pesquisa**. O objetivo é o estudo de manipulação de memória, ponteiros e APIs do sistema operacional em um ambiente controlado e **Single-Player**.

O uso de ferramentas de manipulação de memória em jogos Multiplayer online é estritamente desencorajado, pois viola os Termos de Serviço da maioria das plataformas e prejudica a experiência de outros usuários. Este código não se destina a contornar sistemas Anti-Cheat.

---
*Desenvolvido por Mauri*
