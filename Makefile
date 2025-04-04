NAME = minishell

CC = cc -g
CFLAGS = -Wall -Wextra -I incs -I libft #TODO rajouter -Werror
LDFLAGS = -lreadline

LIBFT_DIR = libft/
SRC_DIR = src/
PARSING_DIR = parsing/
FREE_DIR = free/
BUILT_DIR = built_in/
EXEC_DIR = exec/
OBJ_DIR = obj/
LIBFT = $(LIBFT_DIR)libft.a

PARSING = prompt.c \
	env_list.c \
	parsing.c \
	ll_token.c \
	parsing_utils.c \
	parsing_error.c \
	binary_tree.c \
	tds_exec.c \

FREE = exit_free.c \
	free_struct.c\

BUILT_IN = empty.c \

EXEC = empty_too.c \

SRC = $(addprefix $(PARSING_DIR), $(PARSING)) \
	$(addprefix $(FREE_DIR), $(FREE)) \
	$(addprefix $(BUILT_DIR), $(BUILT_IN)) \
	$(addprefix $(EXEC_DIR), $(EXEC)) \


OBJ = main.o \
	$(PARSING:.c=.o) \
	$(FREE:.c=.o) \
	$(BUILT_IN:.c=.o) \
	$(EXEC:.c=.o) \


SRCS += src/main.c \
	$(addprefix $(SRC_DIR), $(SRC)) 

OBJS = $(addprefix $(OBJ_DIR), $(OBJ))

all:$(NAME)

$(NAME): $(OBJS) $(LIBFT)
	$(CC) $(CFLAGS) $(LDFLAGS) $(OBJS) $(LIBFT) -o $(NAME)

$(OBJ_DIR)main.o: $(SRC_DIR)main.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)%.o : $(SRC_DIR)$(PARSING_DIR)%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) $< -c -o $@

$(OBJ_DIR)%.o : $(SRC_DIR)$(FREE_DIR)%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) $< -c -o $@

$(OBJ_DIR)%.o : $(SRC_DIR)$(BUILT_DIR)%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) $< -c -o $@

$(OBJ_DIR)%.o : $(SRC_DIR)$(EXEC_DIR)%.c | $(OBJ_DIR)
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
