# FILE: Aleksander-Sapieha/Crime-World/makefile
# COPYRIGHT: Public domain
# PURPOSE: Build script for the Crime-World project
# CONTACT: Aleksander Sapieha <sourceguy68@gmail.com> 
#

CC = g++ # C++ compiler
CFLAGS = -std=c++26
CPPFLAGS = -Isrc

SRC = src/main.cpp src/player.cpp src/save.cpp
HEADERS = src/player.hpp src/save.hpp
UNITY_SRC = build/crime-world.cpp
TARGET = build/crime

.PHONY: all linux clean

all: linux

linux: $(TARGET)

$(TARGET): $(UNITY_SRC)
	@$(CC) $(CFLAGS) $(CPPFLAGS) $(UNITY_SRC) -o $@

$(UNITY_SRC): $(SRC) $(HEADERS) | build
	@printf '#include "../src/main.cpp"\n#include "../src/player.cpp"\n#include "../src/save.cpp"\n' > $@

build:
	@mkdir -p build

clean:
	@rm -rf build