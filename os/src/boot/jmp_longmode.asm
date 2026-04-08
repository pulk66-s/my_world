bits 32
global long_mode_trampoline

long_mode_trampoline:
    mov edi, [esp+4]        ; sauvegarder kernel_entry

    ; 1. activer PAE — CR4.PAE=1
    mov eax, cr4
    or  eax, (1 << 5)
    mov cr4, eax

    ; 2. activer EFER.LME
    mov ecx, 0xC0000080
    rdmsr
    or  eax, (1 << 8)
    wrmsr

    ; 3. activer CR0.PG — long mode actif ici
    mov eax, cr0
    or  eax, (1 << 31)
    or  eax, (1 << 5)       ; NE
    and eax, ~(1 << 2)      ; EM=0
    and eax, ~(1 << 1)      ; MP=0
    mov cr0, eax


    ; ; PAUSE ICI pour inspecter les page tables
    ; jmp $               ; boucle infinie ← ajoute ça temporairement

    ; 4. far jump IMMÉDIATEMENT — flush pipeline
    jmp 0x18:long_mode_entry

bits 64
long_mode_entry:
    mov ax, 0x20
    mov ds, ax
    mov es, ax
    mov ss, ax
    xor ax, ax
    mov fs, ax
    mov gs, ax
    mov rsp, 0x3FFFF0

    mov rax, rdi
    call rax

    hlt