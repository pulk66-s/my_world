CC		:= gcc
CFLAGS	:= -W -Wall -Wextra
NAME	:= cc
SRC		:= src/main.c
OBJ		:= $(SRC:.c=.o)

all: $(NAME)

clean:
	$(RM) $(OBJ)

fclean: clean
	$(RM) $(NAME)

re: fclean all

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $?

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $?
