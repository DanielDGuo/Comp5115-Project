CC = gcc

CFLAGS = -Wall -Wextra -std=c11 -O2

PKG_CFLAGS = $(shell pkg-config --cflags sdl2 cglm)
PKG_LIBS = $(shell pkg-config --libs sdl2 cglm)

TARGET = build/program.exe

SRC = src/*

all: $(TARGET)

$(TARGET): $(SRC)
	mkdir -p build
	$(CC) $(CFLAGS) $(PKG_CFLAGS) $(SRC) -o $(TARGET) $(PKG_LIBS)

run: all
	./$(TARGET)

clean:
	rm -rf build

.PHONY: all run clean
