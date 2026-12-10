# FILE: Aleksander-Sapieha/Crime-World/makefile
# COPYRIGHT: Public domain
# PURPOSE: Build script for the Crime-World project
# CONTACT: Aleksander Sapieha <sourceguy68@gmail.com> 
#

CC = g++ # C++ compiler
CFLAGS = -std=c++26

SRC = src/main.cpp src/player.cpp src/save.cpp

all: linux windows

linux:
	@mkdir -p build
	@$(CC) $(CFLAGS) $(SRC) -o build/crime

windows:
	@mkdir -p build
	@x86_64-w64-mingw32-g++ $(CFLAGS) $(SRC) -lstdc++exp -o build/CrimeWorld.exe

clean:
	@rm -rf build