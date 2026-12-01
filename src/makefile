

all: asm c
	@ld write.o read.o start.o time.o crime_io.o crime_str.o crime_random.o crime_time.o player.o main.o -o crime

asm:
	@nasm -f elf64 start.lnasm64 -o start.o
	@nasm -f elf64 write.lnasm64 -o write.o
	@nasm -f elf64 read.lnasm64 -o read.o
	@nasm -f elf64 time.lnasm64 -o time.o

c:
	@gcc -c main.c -o main.o -ffreestanding -fno-stack-protector -fno-pie -fno-asynchronous-unwind-tables -nostdlib
	@gcc -c crime_io.c -o crime_io.o -ffreestanding -fno-stack-protector -fno-pie -fno-asynchronous-unwind-tables -nostdlib
	@gcc -c crime_str.c -o crime_str.o -ffreestanding -fno-stack-protector -fno-pie -fno-asynchronous-unwind-tables -nostdlib
	@gcc -c player.c -o player.o -ffreestanding -fno-stack-protector -fno-pie -fno-asynchronous-unwind-tables -nostdlib
	@gcc -c crime_random.c -o crime_random.o -ffreestanding -fno-stack-protector -fno-pie -fno-asynchronous-unwind-tables -nostdlib
	@gcc -c crime_time.c -o crime_time.o -ffreestanding -fno-stack-protector -fno-pie -fno-asynchronous-unwind-tables -nostdlib

clean:
	@rm -rf *.o crime

install: all
	@install -m 755 crime /usr/local/bin/crime