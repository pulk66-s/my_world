section .data

    HEX_DIGITS db "0123456789ABCDEF"
    
section .text

global putn
global puth
global putchar

;; Print a char to stdout
;; edi = char to print
putchar:
    push eax
    mov eax, 1
    int 0x80

;; Print a int to stdout
;; rdi = int to print
putn:
    
