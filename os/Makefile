LD				:= ld
BOOT_LD_FLAGS	:= -m elf_i386 -T src/boot/linker.ld --oformat binary
KERNEL_LD_FLAGS	:= -m elf_x86_64 -T src/kernel/linker.ld
CC				:= gcc
CFLAGS			:= -W -Wall -Wextra -ffreestanding -fno-stack-protector -nostdlib -fno-pic -I./inc
AS				:= nasm
ASF				:= -f elf32
BOOT_ASM_SRC	:= src/boot/boot.asm \
				src/boot/jmp_longmode.asm
BOOT_C_SRC		:= src/boot/boot_stage2.c	\
				src/boot/vga.c				\
				src/boot/string.c			\
				src/boot/gdt.c				\
				src/boot/cr4.c				\
				src/boot/paging.c			\
				src/boot/ata.c
BOOT_OBJ		:= $(BOOT_ASM_SRC:.asm=.o) $(BOOT_C_SRC:.c=.o)
BOOT			:= boot.bin
KERNEL			:= kernel.elf
KERNEL_SRC		:= src/kernel/kernel.c
KERNEL_OBJ		:= $(KERNEL_SRC:.c=.o)
OS				:= my_os.bin

KERNEL_SECTOR   = $(shell echo $$(( $$(wc -c < $(BOOT)) / 512 )))

all: $(OS)

clean:
	$(RM) $(BOOT_OBJ)
	$(RM) $(KERNEL_OBJ)

fclean: clean
	$(RM) $(OS)
	$(RM) $(KERNEL)
	$(RM) $(BOOT)

re: fclean all

run: $(OS)
	qemu-system-x86_64 -drive format=raw,file=$(OS) -enable-kvm

run_debug: $(KERNEL)
	qemu-system-i386 -drive format=raw,file=$(OS) -s -S -accel tcg

$(OS): $(KERNEL) $(BOOT)
	dd if=/dev/zero    of=$@ bs=512 count=2048  2>/dev/null
	dd if=$(BOOT)      of=$@ bs=512 conv=notrunc,sync 2>/dev/null
	dd if=$(KERNEL)    of=$@ bs=512 conv=notrunc seek=$(KERNEL_SECTOR) 2>/dev/null
	@echo "kernel.elf au secteur $(KERNEL_SECTOR)"

$(KERNEL): $(KERNEL_OBJ)
	$(LD) $(KERNEL_LD_FLAGS) $^ -o $@

$(BOOT): $(BOOT_OBJ)
	$(LD) $(BOOT_LD_FLAGS) -o $@ $^

%.o: %.asm
	$(AS) $(ASF) -o $@ $^

src/boot/%.o: src/boot/%.c
	$(CC) $(CFLAGS) -m32 -o $@ -c $^

src/kernel/%.o: src/kernel/%.c
	$(CC) $(CFLAGS) -m64 -o $@ -c $^
