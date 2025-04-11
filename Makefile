NAME = minishell

CC = cc -g
CFLAGS = -Wall -Wextra -I incs -I libft #TODO rajouter -Werror
LDFLAGS = -lreadline

LIBFT_DIR = libft/
SRC_DIR = src/
PARSING_DIR = parsing/
EXEC_DIR = exec/
OBJ_DIR = obj/
LIBFT = $(LIBFT_DIR)libft.a

PARSING = init_env.c \

EXEC = tds_exec.c \
	manage_op.c \
	manage_cmd.c \
	init_fake_tds.c \


SRC = $(addprefix $(PARSING_DIR), $(PARSING)) \
	$(addprefix $(EXEC_DIR), $(EXEC)) \


OBJ = main.o \
		init_fake_tds.o \
	$(PARSING:.c=.o) \
	$(EXEC:.c=.o) \


SRCS += src/main.c \
		src/init_fake_tds.c \
	$(addprefix $(SRC_DIR), $(SRC)) 

OBJS = $(addprefix $(OBJ_DIR), $(OBJ))

all:$(NAME)

$(NAME): $(OBJS) $(LIBFT)
	$(CC) $(CFLAGS) $(LDFLAGS) $(OBJS) $(LIBFT) -o $(NAME)

$(OBJ_DIR)main.o: $(SRC_DIR)main.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)init_fake_tds.o: $(SRC_DIR)init_fake_tds.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)%.o : $(SRC_DIR)$(PARSING_DIR)%.c | $(OBJ_DIR)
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
