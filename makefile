# FILE: Aleksander-Sapieha/Crime-World/makefile
# COPYRIGHT: Public domain
# PURPOSE: Build script for the Crime-World project
# CONTACT: Aleksander Sapieha <sourceguy68@gmail.com> 
#

# Constants
CC = g++ # C++ compiler for Linux
WINCC = x86_64-w64-mingw32-g++ # C++ compiler for Windows
NASM = nasm # Assembler for both
CFLAGS = -std=c++26

# Build both Windows and Linux
all: linux windows

# LINUX
# Link all object files into an ELF executable
linux: c
	@$(CC) build/main.o build/player.o -o build/crime

# Compile all C files to object files
c:
	@mkdir -p build
	@$(CC) $(CFLAGS) -c src/main.cpp -o build/main.o
	@$(CC) $(CFLAGS) -c src/player.cpp -o build/player.o

# Build and install the game. You can start it by running "crime" as a command
install: linux
	@install -m 755 build/crime /usr/local/bin/crime

# WINDOWS
# Link all object files into a Windows executable
windows:
	@mkdir -p build
	@$(WINCC) $(CFLAGS) -c src/main.cpp -o build/main.obj
	@$(WINCC) $(CFLAGS) -c src/player.cpp -o build/player.obj
	@$(WINCC) build/main.obj build/player.obj -o build/CrimeWorld.exe

# Delete all build files
clean:
	@rm -f src/*.o src/*.obj build/*.obj build/*.o src/crime src/CrimeWorld.exe build/crime build/CrimeWorld.exe