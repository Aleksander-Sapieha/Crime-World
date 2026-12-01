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

# Flags used to disable libc
CFLAGS = -c -ffreestanding -fno-stack-protector -fno-pie -fno-asynchronous-unwind-tables -nostdlib

# C files
CFILES = main.c crime_io.c crime_str.c player.c crime_random.c crime_time.c

# Build both Windows and Linux
all: linux windows

# LINUX
# Link all object files into an ELF executable
linux: asm c
	@ld write.o read.o start.o time.o crime_io.o crime_str.o crime_random.o crime_time.o player.o main.o -o crime

# Assemble all .lnasm64 files to object files
asm:
	@$(NASM) -f elf64 start.lnasm64 -o start.o
	@$(NASM) -f elf64 write.lnasm64 -o write.o
	@$(NASM) -f elf64 read.lnasm64 -o read.o
	@$(NASM) -f elf64 time.lnasm64 -o time.o

# Compile all C files to object files
c:
	@$(CC) $(CFLAGS) main.c -o main.o
	@$(CC) $(CFLAGS) crime_io.c -o crime_io.o
	@$(CC) $(CFLAGS) crime_str.c -o crime_str.o
	@$(CC) $(CFLAGS) player.c -o player.o
	@$(CC) $(CFLAGS) crime_random.c -o crime_random.o
	@$(CC) $(CFLAGS) crime_time.c -o crime_time.o

# Build and install the game. You can start it by running "crime" as a command
install: linux
	@install -m 755 crime /usr/local/bin/crime

# WINDOWS
# Build for windows
windows:
	@$(NASM) -f win64 start.wnasm64 -o start.obj
	@$(NASM) -f win64 time.wnasm64 -o time.obj
	@$(NASM) -f win64 write.wnasm64 -o write.obj
	@$(NASM) -f win64 read.wnasm64 -o read.obj
	@$(WINCC) $(CFLAGS) main.c -o main.obj
	@$(WINCC) $(CFLAGS) crime_io.c -o crime_io.obj
	@$(WINCC) $(CFLAGS) crime_str.c -o crime_str.obj
	@$(WINCC) $(CFLAGS) player.c -o player.obj
	@$(WINCC) $(CFLAGS) crime_random.c -o crime_random.obj
	@$(WINCC) $(CFLAGS) crime_time.c -o crime_time.obj
	@$(WINCC) -nostdlib -Wl,-e,_start -Wl,--subsystem,console start.obj time.obj write.obj read.obj main.obj crime_io.obj crime_str.obj crime_random.obj crime_time.obj player.obj -lkernel32 -lntdll -o CrimeWorld.exe

# BOTH
# Delete all build files
clean:
	@rm -f *.o *.obj crime CrimeWorld.exe
