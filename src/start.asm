extern crime_main
section .text
    global _start

_start:
    call crime_main
    mov edi, eax
    mov eax, 60
    syscall
