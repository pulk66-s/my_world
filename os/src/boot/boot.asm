[bits 16]
[org 0x7c00]
    jmp _start

    WELCOME_MESSAGE db "Hello World", 0x0

_start:
    mov bx, WELCOME_MESSAGE
    call log_str
    mov al, '!'
    call log_char
    mov al, 0x0D
    call log_char
    mov al, 0x0A
    call log_char
    mov ax, 21
    call log_int
;; mov bx, WELCOME_MESSAGE
;; call log
;; mov bx, 4321
;; call log_int
;; call detect_disk
;; call ram_E820
;; jmp switch_32bit
loop:
    jmp loop

;; ram_E820:
;;     mov eax, 0xE820
;;     int 0x15

;;     ;; This is the full process to go from 16bit to 32bit
;;     ;; - First enable A20 to avoid corrupted CPU writing
;; switch_32bit:
;; .enable_a20:
;;     ;; Fast A20 method
;;     in al, 0x92
;;     or al, 0x02
;;     and al, 0xFE
;;     out 0x92, al
;;     jmp loop

;;     ;; Detect and log which disk to load 
;; DETECT_DISK_SUCCESS_MSG db "Successfully detected hard drive", 0x0D, 0x0A, 0x0
;; DETECT_DISK_FAILURE_MSG db "failed to detect hard drive", 0x0D, 0x0A, 0x0
;; NB_DISK_MESSAGE db "Number of disks: ", 0x0
;; HEAD_MESSAGE db "Number of heads: ", 0x0
;; NL db 0x0D, 0x0A, 0x0

;; detect_disk:
;;     mov ah, 0x08
;;     mov dl, 0x80                ; 0x80 = First hard drive
;;     int 0x13
;;     jc .detect_disk_err
;;     mov bx, DETECT_DISK_SUCCESS_MSG
;;     call log
;; .print_disk_details:
;;     ;; Print number of disks
;;     mov bx, NB_DISK_MESSAGE
;;     call log
;;     xor bx, bx
;;     mov bl, dl
;;     call log_int
;;     mov bx, NL
;;     call log

;;     ;; Print number of heads
;;     mov bx, HEAD_MESSAGE
;;     call log
;;     xor bx, bx
;;     mov bl, dh
;;     call log_int
;;     mov bx, NL
;;     call log
;;     jmp .detect_disk_end
;; .detect_disk_err:
;;     mov bx, DETECT_DISK_FAILURE_MSG
;;     call log
;; .detect_disk_end:    
;;     ret

;; Log char symbol
;; al = char to print
log_char:
    push ax
    mov ah, 0x0E
    int 0x10
    pop ax
    ret

;; Log string
;; bx = ASCIIZ string to print
log_str:
    push ax
.loop:
    cmp byte [bx], 0
    je .end
    mov al, byte [bx]
    call log_char
    inc bx
    jmp .loop
.end:
    pop ax
    ret

;; Log int
;; ax = int to print
log_int:
    push bx
    mov bx, 10
    div bx
    add ax, '0'                 ; Convert to ASCII digit
    call log_char
.end:
    pop bx
    ret

times 510 - ($-$$) db 0
dw 0xAA55
