LD				:= ld
LD_FLAGS		:= -m elf_i386 -T linker.ld --oformat binary
CC				:= gcc
CFLAGS			:= -W -Wall -Wextra -m32 -ffreestanding -fno-stack-protector -nostdlib -fno-pic -I./inc
AS				:= nasm
ASF				:= -f elf32
BOOT_ASM_SRC	:= src/boot/boot.asm
BOOT_C_SRC		:= src/boot/boot_stage2.c	\
				src/boot/vga.c				\
				src/boot/string.c
BOOT_OBJ		:= $(BOOT_ASM_SRC:.asm=.o) $(BOOT_C_SRC:.c=.o)
BOOT			:= boot.bin
KERNEL			:= kernel.bin
KERNEL_SRC		:= 
KERNEL_OBJ		:= $(KERNEL_SRC:.c=.o)


all: $(KERNEL)

clean:
	$(RM) $(BOOT_OBJ)
	$(RM) $(KERNEL_OBJ)

fclean: clean

re: fclean all

run: $(KERNEL)
	qemu-system-x86_64 -drive format=raw,file=$(KERNEL)

run_debug: $(KERNEL)
	qemu-system-i386 -drive format=raw,file=$(KERNEL) -s -S 

$(KERNEL): $(BOOT_OBJ) $(KERNEL_OBJ)
	$(LD) $(LD_FLAGS) -o $@ $^

$(BOOT): $(BOOT_OBJ)
	$(AS) $(ASF) $^ -o $@

%.o: %.asm
	$(AS) $(ASF) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -o $@ -c $^
