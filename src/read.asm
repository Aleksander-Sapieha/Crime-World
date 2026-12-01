global read_input

section .text

read_input:
    mov rdx, rsi
    mov rsi, rdi
    xor rdi, rdi
    xor rax, rax
    syscall
    ret
