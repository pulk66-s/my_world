[bits 64]
global _start

section .data

    HELLO_WORLD db "Hello World!", 0x0A, 0x00

section .text

extern putchar
extern putstr

_start:
    mov rdi, HELLO_WORLD
    call putstr
    mov rdi, rax
    mov rax, 60
    syscall
