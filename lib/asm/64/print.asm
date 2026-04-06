section .data

section .text

extern strlen

global putchar
global putstr


;; Print a string in a specific fd
;; rdi = String to print
;; rsi = fd to print to
putstrfd:
    push rdx
    push rsi

    call strlen

    mov rdx, rax                ; Size to print
    mov rax, 1                  ; Write syscall
    mov rsi, rdi                ; Buffer
    pop rdi                     ; FD to print
    syscall

    pop rdx
    ret

;; Print a string in stdout
;; rdi = string to print
putstr:
    push rsi

    mov rsi, 1
    call putstrfd

    pop rsi
    ret

;; Print a char in stdout
;; rdi = Char to print
putchar:
    push rsi
    push rdx
    push rdi

    mov rax, 1                  ; Write syscall
    mov rsi, rsp                ; buff
    mov rdi, 1                  ; fd
    mov rdx, 1                  ; Size
    syscall

    pop rdi
    pop rdx
    pop rsi
    ret
    
