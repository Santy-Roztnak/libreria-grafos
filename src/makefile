all: bin/prueba_basica.exe

bin/prueba_basica.exe: src/main.cpp \
                       src/lista/node_lista.h \
                       src/lista/node_adyacente.h \
                       src/lista/grafo_lista.h \
                       src/lista/grafo_lista.cpp \
                       src/matriz/grafo_matriz.h \
                       src/matriz/grafo_matriz.cpp \
                       src/recorridos/recorridos.h \
                       src/recorridos/recorridos.cpp
	if not exist bin mkdir bin
	g++ -std=c++17 -Wall -Wextra -Isrc/lista -Isrc/matriz -Isrc/recorridos src/main.cpp -o bin/prueba_basica.exe

clean:
	if exist bin\prueba_basica.exe del /Q bin\prueba_basica.exe

run: bin/prueba_basica.exe
	.\bin\prueba_basica.exe

.PHONY: all clean run