[bits 16]
[org 0x7c00]
    jmp _start

    NL db 0x0D, 0x0A, 0x0
    WELCOME_MESSAGE db "Hello World", 0x0D, 0x0A, 0x0

    HEX_DIGITS db "0123456789ABCDEF"

    DETECT_DISK_SUCCESS_MSG db "Successfully detected hard drive", 0x0D, 0x0A, 0x0
    DETECT_DISK_FAILURE_MSG db "failed to detect hard drive", 0x0D, 0x0A, 0x0
    READ_DISK_ERR_MSG db "Failed to read disk", 0x0D, 0x0A, 0x0
    READ_DISK_SUCCESS_MSG db "Succeed to read disk", 0x0D, 0x0A, 0x0
    NB_DISK_MESSAGE db "Number of disks: ", 0x0
    HEAD_MESSAGE db "Number of heads: ", 0x0

_start:
    xor ax, ax
    mov ds, ax      ; DS = 0
    mov es, ax      ; ES = 0
    mov ss, ax
    mov sp, 0x7C00

    mov ax, WELCOME_MESSAGE
    call log_str

    call detect_disk
    cmp ax, 1                   ; ax should be 0x80 (first HDD)
    je loop
    mov dl, al    
    mov al, 5
    mov bx, 0x7e00              ; Right after the boot signature
    call read_disk
    cmp ax, 1
    je loop
    call detect_ram_E820
    jmp loop
    jmp switch_32bit
loop:
    jmp loop

;; Read disk sectors
;; al = number of sectors to read
;; bx = destination address in memory (it will be loaded at 00:bx)
;; dl = Disk to read from
;; Return:
;; ax = Status code (0 if success, 1 if error)
read_disk:
    push dx
    push ax
    mov ah, 0x02
    mov ch, 0                  ; Cylinder number
    mov cl, 2                  ; Sector number (starts at 1)
    mov dh, 0                  ; Head number
    int 0x13
    jc .read_disk_err
    mov ax, READ_DISK_SUCCESS_MSG
    call log_str
    mov ax, 0x0
    jmp .done
.read_disk_err:
    mov al, ah
    xor ah, ah
    call log_hex
    mov ax, NL
    call log_str
    mov ax, READ_DISK_ERR_MSG
    call log_str
    mov ax, 1
.done:
    pop dx
    pop cx
    ret



;; Detect and log which disk to load
;; Return
;; ax = Disk detected (1 when error)
detect_disk:
    mov ah, 0x08
    mov dl, 0x80                ; 0x80 = First hard drive
    int 0x13
    jc .detect_disk_err
    mov ax, DETECT_DISK_SUCCESS_MSG
    call log_str
.print_disk_details:
;; Print number of disks
    mov ax, NB_DISK_MESSAGE
    call log_str
    xor ax, ax
    mov al, dl
    call log_int
    mov ax, NL
    call log_str
;; Print number of heads
    mov ax, HEAD_MESSAGE
    call log_str
    xor ax, ax
    mov al, dh
    call log_int
    mov ax, NL
    call log_str
    mov ax, 0x80
    jmp .detect_disk_end
.detect_disk_err:
    mov ax, DETECT_DISK_FAILURE_MSG
    call log_str
    mov ax, 1
.detect_disk_end:    
    ret

;; Log char symbol
;; al = char to print
log_char:
    push ax
    mov ah, 0x0E
    int 0x10
    pop ax
    ret

;; Log string
;; ax = ASCIIZ string to print
log_str:
    push bx
    mov bx, ax
.loop:
    cmp byte [bx], 0
    je .end
    mov al, byte [bx]
    call log_char
    inc bx
    jmp .loop
.end:
    pop bx
    ret

;; Log int
;; ax = int number
log_int:
.zero_check:
    test ax, ax
    jnz .neg_check
    push ax
    xor ah, ah
    mov al, '0'
    call log_char
    pop ax
.neg_check:
    cmp ax, 0
    jg .loop
    push ax
    xor ah, ah
    mov al, '-'
    call log_char
    pop ax
.loop:
    push bx
    test ax, ax
    jz .done
    mov bl, 10
    div bl
    push ax
    xor ah, ah
    call .loop
    pop ax
    mov al, ah
    xor ah, ah
    add al, '0'
    call log_char
.done:
    pop bx
    ret

log_hex:
.prefix_print:
    push ax
    mov al, '0'
    call log_char
    mov al, 'x'
    call log_char
    pop ax

.zero_check:
    test ax, ax
    jnz .loop
    mov al, '0'
    call log_char
    ret

.loop:
    push bx
    push dx
    xor dx, dx
    mov bx, 16
    div bx
    push ax
    push dx
    test ax, ax
    jz .print_digit
    call log_hex.loop
.print_digit:
    pop ax
    pop bx
    mov bx, HEX_DIGITS
    add bx, ax
    mov al, [bx]
    call log_char
    pop dx
    pop bx
    ret

times 510 - ($-$$) db 0
dw 0xAA55

;; Fetch the memory mapping of the actual PC so we can find see how is structured
;; the actual ram

E820_entry:
.base: dq 0x00
.length: dq 0x00
.type: dd 0x00
.acpi: dd 0x00
E820_end:
    ; Size of the structure we want to fill in, 20 bytes in this case
    ; 20 tells the BIOS that we are just looking for basic structure
E820_STRUCT_SIZE equ 20
SMAP_SIGN equ 0x534D4150
BASE_STR db "Base: ", 0x00
LENGTH_STR db "Length: ", 0x00
TYPE_STR db "Type: ", 0x00
ACPI_STR db "ACPI: ", 0x00
BX_STR db "bx: ", 0X00
INT15_ERR db "Int 0x15 error", 0x0D, 0x0A, 0x00
INT15_SUCCESS db "Int 0x15 Success", 0x0D, 0x0A, 0x00
detect_ram_E820:
    push ax
    push ebx
    push ecx
    push edx
    xor ebx, ebx
.loop:
    mov di, E820_entry
    mov eax, 0xE820
    mov ecx, E820_STRUCT_SIZE
    mov edx, SMAP_SIGN
    int 0x15
    jc .int_error
    cmp eax, SMAP_SIGN
    jne .done
    jmp .print_sector
.int_error:
    mov ax, INT15_ERR
    call log_str
    ret
.print_sector:
    mov ax, BASE_STR
    call log_str
    mov ax, [E820_entry.base + 6]
    call log_hex
    mov al, ' '
    call log_char
    mov ax, [E820_entry.base + 4]
    call log_hex
    mov al, ' '
    call log_char
    mov ax, [E820_entry.base + 2]
    call log_hex
    mov al, ' '
    call log_char
    mov ax, [E820_entry.base]
    call log_hex
    mov al, ' '
    call log_char

    mov ax, LENGTH_STR
    call log_str
    mov ax, [E820_entry.length + 6]
    call log_hex
    mov al, ' '
    call log_char
    mov ax, [E820_entry.length + 4]
    call log_hex
    mov al, ' '
    call log_char
    mov ax, [E820_entry.length + 2]
    call log_hex
    mov al, ' '
    call log_char
    mov ax, [E820_entry.length]
    call log_hex
    mov al, ' '
    call log_char

    mov ax, TYPE_STR
    call log_str
    mov ax, [E820_entry.type + 2]
    call log_hex
    mov al, ' '
    call log_char
    mov ax, [E820_entry.type]
    call log_hex
    mov al, ' '
    call log_char

    mov ax, ACPI_STR
    call log_str
    mov ax, [E820_entry.acpi + 2]
    call log_hex
    mov ax, ' '
    call log_char
    mov ax, [E820_entry.acpi]
    call log_hex
    mov ax, ' '
    call log_char

    mov ax, BX_STR
    call log_str
    mov ax, bx
    call log_hex
    mov ax, NL
    call log_str
    test bx, bx
    jz .done
    jmp .loop
.done:
    pop edx
    pop ecx
    pop ebx
    pop ax
    ret

;; This is the full process to go from 16bit to 32bit
;; - First enable A20 to avoid corrupted CPU writing
switch_32bit:
.enable_a20:
;; Fast A20 method
    in al, 0x92
    or al, 0x02
    and al, 0xFE
    out 0x92, al
    jmp loop

TOTAL_SECTORS equ 10
times 512 * TOTAL_SECTORS - ($-$$) db 0
