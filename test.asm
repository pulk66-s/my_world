[bits 64]
global _start

section .data
    DIGITS db "0123456789"
    HEX_DIGITS db "0123456789ABCDEF"
    MSG db "Hello World!", 0x0D, 0x0A, 0x0
    NL db 0x0D, 0x0A, 0x0
    NEG_SIGN db '-'
    HEX_PREFIX db "0x", 0x0

section .text
_start:
    mov rax, 0xABCDEF543210
    call print_hex
    mov rax, NL
    call print_string
    mov rdi, 0
    mov rax, 60
    syscall

;; Print a string in stdout
;; rax = ASCIIZ String
print_string:
    push rdx
    push rsi
    push rdi

    mov rsi, rax
    call strlen
    mov rdx, rax
    mov rdi, 1
    mov rax, 1
    syscall

    pop rdi
    pop rsi
    pop rdx
    ret

;; Print a char
;; rax = Char to print
print_char:
    push rdx
    push rsi
    push rax

    mov rdx, 1
    mov rsi, rax
    mov rax, 1
    syscall

    pop rax
    pop rsi
    pop rdx
    ret

;; Print an int in stdout
;; rax = int to print
print_int:
    test rax, rax
    jnz .neg_check
    mov rax, DIGITS
    call print_char
    ret
.neg_check:
    cmp rax, 0
    jg .loop
    push rax
    mov rax, NEG_SIGN
    call print_char
    pop rax
    push rdx
    mov rdx, -1
    mul rdx
    pop rdx
.loop:
    push rbx
    push rdx
    test rax, rax
    jz .end
    xor rdx, rdx
    mov rbx, 10
    div rbx
    call .loop
    mov rax, DIGITS
    add rax, rdx
    call print_char
.end:
    pop rdx
    pop rbx
    ret

;; Print an int in stdout
;; rax = int to print
print_hex:
.print_prefix:
    push rax
    mov rax, HEX_PREFIX
    call print_string
    pop rax
.zero_check:
    test rax, rax
    jnz .loop
    mov rax, DIGITS
    call print_char
    ret
.loop:
    push rdx
    push rbx
    test rax, rax
    jz .end
    xor rdx, rdx
    mov rbx, 16
    div rbx
    call .loop
    push rax
    mov rax, rdx
    add rax, HEX_DIGITS
    call print_char
    pop rax
.end:
    pop rbx
    pop rdx
    ret

;; Find the length of a string
;; rax = String to get the length
;; Return
;; rax = length of string
strlen:
    push rbx
    xor rbx, rbx
.loop:
    cmp byte [rax], 0
    je .end
    inc rbx
    inc rax
    jmp .loop
.end:
    mov rax, rbx
    pop rbx
    ret
  
