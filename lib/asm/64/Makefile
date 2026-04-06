AS		:= nasm
ASFLAGS	:= -f elf64 -g
LD		:= ld
NAME	:= main
SRC		:= main.asm	\
		string.asm	\
		print.asm
OBJ		:= $(SRC:.asm=.o)

all: $(NAME)

clean:
	$(RM) $(OBJ)
	$(RM) #*#
	$(RM) *~

fclean: clean
	$(RM) $(NAME)

re: fclean all

$(NAME): $(OBJ)
	$(LD) $^ -o $@

%.o: %.asm
	$(AS) $(ASFLAGS) -o $@ $<
