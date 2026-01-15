# Makefile para la Práctica 4 - Gestión de Eventos

CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++11 -g -Iinclude
LDFLAGS = 
SRC_DIR = src
INC_DIR = include
BUILD_DIR = build
SOURCES = $(SRC_DIR)/evento.cpp $(SRC_DIR)/arboleventos.cpp $(SRC_DIR)/main.cpp
OBJECTS = $(BUILD_DIR)/evento.o $(BUILD_DIR)/arboleventos.o $(BUILD_DIR)/main.o
EXECUTABLE = gestion_eventos

all: $(EXECUTABLE)

$(EXECUTABLE): $(OBJECTS)
	@echo "Enlazando ejecutable..."
	$(CXX) $(OBJECTS) -o $(EXECUTABLE) $(LDFLAGS)
	@echo "Compilacion completada: $(EXECUTABLE)"

$(BUILD_DIR)/evento.o: $(SRC_DIR)/evento.cpp $(INC_DIR)/evento.hpp
	@mkdir -p $(BUILD_DIR)
	@echo "Compilando evento.cpp..."
	$(CXX) $(CXXFLAGS) -c $(SRC_DIR)/evento.cpp -o $(BUILD_DIR)/evento.o

$(BUILD_DIR)/arboleventos.o: $(SRC_DIR)/arboleventos.cpp $(INC_DIR)/arboleventos.hpp $(INC_DIR)/evento.hpp
	@mkdir -p $(BUILD_DIR)
	@echo "Compilando arboleventos.cpp..."
	$(CXX) $(CXXFLAGS) -c $(SRC_DIR)/arboleventos.cpp -o $(BUILD_DIR)/arboleventos.o

$(BUILD_DIR)/main.o: $(SRC_DIR)/main.cpp $(INC_DIR)/arboleventos.hpp $(INC_DIR)/evento.hpp
	@mkdir -p $(BUILD_DIR)
	@echo "Compilando main.cpp..."
	$(CXX) $(CXXFLAGS) -c $(SRC_DIR)/main.cpp -o $(BUILD_DIR)/main.o

clean:
	@echo "Limpiando archivos generados..."
	@rm -rf $(BUILD_DIR)/*.o $(EXECUTABLE)
	@echo "Limpieza completada."

.PHONY: all clean