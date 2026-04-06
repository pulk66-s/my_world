section .text

global strlen

;; Strlen function
;; rdi = ASCIIZ string
;; Return
;; rax = size
strlen:
    push rdi
    xor rax, rax
.loop:
    cmp byte [rdi], 0x00
    je .done
    inc rax
    inc rdi
    jmp .loop
.done:
    pop rdi
    ret
    
