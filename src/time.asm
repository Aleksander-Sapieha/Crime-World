global get_time

section .bss
    global time_buffer
    time_buffer resb 20

section .text
get_time:
    ; Read the current time from the CMOS
    mov rax, 201
    mov rdi, 0
    syscall
    mov [time_buffer], rax
    ret

