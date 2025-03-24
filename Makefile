NAME = minishell

CC = cc
CFLAGS = -Wall -Wextra -I incs -I libft #TODO rajouter -Werror
LDFLAGS = -lreadline

LIBFT_DIR = libft/
SRC_DIR = src/
OBJ_DIR = obj/
LIBFT = $(LIBFT_DIR)libft.a

SRC = main.c \
	prompt.c \
	env_list.c \
	parsing.c \
	exit_free.c \
	free_struct.c\
	ll_token.c \
	parsing_utils.c \
	parsing_error.c \

OBJ = $(SRC:.c=.o)

SRCS = $(addprefix $(SRC_DIR), $(SRC))
OBJS = $(addprefix $(OBJ_DIR), $(OBJ))

all:$(NAME)

$(NAME): $(OBJS) $(LIBFT)
	$(CC) $(CFLAGS) $(LDFLAGS) $(OBJS) $(LIBFT) -o $(NAME)

$(OBJ_DIR)%.o : $(SRC_DIR)%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) $< -c -o $@

$(OBJ_DIR):
	mkdir -p obj

$(LIBFT):
	make -sC libft -j

clean:
	rm -rf $(OBJ_DIR)
	make fclean -sC $(LIBFT_DIR)

fclean: clean
	rm -f $(NAME)

run: all
	./$(NAME) $(ARGS)

run2: all
	valgrind --show-leak-kinds=all --leak-check=full --suppressions=valgrind.supp ./$(NAME) $(ARGS)

re: fclean all

.PHONY: all fclean clean run run2 re
