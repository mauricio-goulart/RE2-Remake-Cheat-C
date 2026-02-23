# Nome do executavel final
TARGET = bin/cheat.exe

# Onde os arquivos estao (Apontando para a pasta src!)
SRC = src/main3.c src/memory_utils.c src/ui_utils.c
INC = -I include
LIBS = -lpsapi

# Regra principal
all:
	gcc $(SRC) $(INC) -o $(TARGET) $(LIBS)
	@echo [SUCESSO] Build concluido! Executavel gerado na pasta bin.

# Regra para limpar
clean:
	del bin\cheat.exe
	@echo [LIMPANDO] Executavel antigo removido.