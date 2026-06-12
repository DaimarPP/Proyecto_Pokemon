CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17
TARGET = pokemon
SRC = main.cpp Juego/juego.cpp Entrenador/Entrenador.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

clean:
	del /Q $(TARGET).exe 2>nul || true

.PHONY: all clean
