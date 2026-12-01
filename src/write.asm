global write_char

section .bss
    char_buffer resb 1

section .text

write_char:
    mov [rel char_buffer], dil
    mov eax, 1
    mov edi, 1
    lea rsi, [rel char_buffer]
    mov edx, 1
    syscall
    ret
