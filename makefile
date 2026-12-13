# FILE: Aleksander-Sapieha/Crime-World/makefile
# COPYRIGHT: Public domain
# PURPOSE: Build script for the Crime-World project
# CONTACT: Aleksander Sapieha <sourceguy68@gmail.com> 
#

CC = gcc # C++ compiler
CFLAGS = -std=c23

SRC = src/main.c src/player.c src/save.c
HEADERS = src/player.h src/save.h
TARGET = build/crime


all: linux

linux: 
	@mkdir -p build
	@$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

build:
	@mkdir -p build

clean:
	@rm -rf build