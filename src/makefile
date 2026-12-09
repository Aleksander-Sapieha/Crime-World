# FILE: Aleksander-Sapieha/Crime-World/makefile
# COPYRIGHT: Public domain
# PURPOSE: Build script for the Crime-World project
# CONTACT: Aleksander Sapieha <sourceguy68@gmail.com> 
#
# FUNCTIONAL DESCRIPTION:
#   PROGRAM WILL:
#		1. Compile all files into an executable for Windows and Linux

# Constants
CC = gcc # C compiler for Linux
WINCC = x86_64-w64-mingw32-gcc # C compiler for Windows
NASM = nasm # Assembler for both
CFLAGS = -std=c23
# C files
CFILES = main.c player.c

# Build both Windows and Linux
all: linux windows

# LINUX
# Link all object files into an ELF executable
linux: c
	@$(CC) main.o player.o -o crime

# Compile all C files to object files
c:
	@$(CC) $(CFLAGS) -c main.c -o main.o
	@$(CC) $(CFLAGS) -c player.c -o player.o

# Build and install the game. You can start it by running "crime" as a command
install: linux
	@install -m 755 crime /usr/local/bin/crime

# WINDOWS
# Link all object files into a Windows executable
windows:
	@$(WINCC) $(CFLAGS) -c main.c -o main.obj
	@$(WINCC) $(CFLAGS) -c player.c -o player.obj
	@$(WINCC) main.obj player.obj -o CrimeWorld.exe

# Delete all build files
clean:
	@rm -f *.o *.obj crime CrimeWorld.exe
