# FILE: Aleksander-Sapieha/Crime-World/makefile
# COPYRIGHT: Public domain
# PURPOSE: Build script for the Crime-World project
# CONTACT: Aleksander Sapieha <sourceguy68@gmail.com> 
#

CC = gcc # C++ compiler
WCC = x86_64-w64-mingw32-gcc # Windows C compiler
CFLAGS = -std=c23

SRC = src/main.c src/player.c src/save.c
HEADERS = src/player.h src/save.h
TARGET = build/main.o build/player.o build/save.o


all: linux windows

linux: 
	@mkdir -p build
	@$(CC) -c $(CFLAGS) src/main.c -o build/main.o
	@$(CC) -c $(CFLAGS) src/player.c -o build/player.o
	@$(CC) -c $(CFLAGS) src/save.c -o build/save.o
	@$(CC) $(CFLAGS) $(TARGET) -o build/crime

windows:
	@mkdir -p build
	@$(WCC) -c $(CFLAGS) src/main.c -o build/main.o
	@$(WCC) -c $(CFLAGS) src/player.c -o build/player.o
	@$(WCC) -c $(CFLAGS) src/save.c -o build/save.o
	@$(WCC) $(CFLAGS) $(TARGET) -o build/crime.exe

build:
	@mkdir -p build

clean:
	@rm -rf build