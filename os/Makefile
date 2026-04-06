AS		:= nasm
ASF		:= -f bin
BOOT	:= boot.bin
SRC		:= src/boot/boot.asm
OBJ		:= $(SRC:.c=.o)

all: $(BOOT)

clean:
	$(RM) $(BOOT)

fclean: clean

re: fclean all

run: $(BOOT)
	qemu-system-x86_64 -drive format=raw,file=$(BOOT)

run_debug: $(BOOT)
	qemu-system-i386 -drive format=raw,file=$(BOOT) -s -S 

$(BOOT): $(OBJ)
	$(AS) $(ASF) $(OBJ) -o $@

%.o: %.asm
	$(AS) $(ASF) -o $@ -c $<
