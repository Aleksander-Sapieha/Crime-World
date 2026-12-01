#include "crime_io.h"

extern void write_char(char c);

void print(const char *str) {
    while(*str) {
        write_char(*str++);
    }

}

void write(const char *str){
    print(str);
}

