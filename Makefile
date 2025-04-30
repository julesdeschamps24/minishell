NAME = minishell

CC = cc -g
CFLAGS = -Wall -Wextra -I incs -I libft #TODO rajouter -Werror
LDFLAGS = -lreadline

LIBFT_DIR = libft/
SRC_DIR = src/
PARSING_DIR = parsing/
EXEC_DIR = exec/
FREE_DIR = free/
BUILT_IN_DIR = built_in/
SIGNAL_DIR = signal/
OBJ_DIR = obj/
LIBFT = $(LIBFT_DIR)libft.a

PARSING = init_env.c \
	init_data.c \
	binary_tree.c \
	ll_token.c \
	parsing_error.c \
	parsing_utils.c \
	parsing.c \
	prompt.c \
	# tds.c \

EXEC = tds_exec.c \
	manage_op.c \
	manage_cmd.c \
	manage_built_in.c \
	ft_wait_pid.c \

FREE = exit_free.c \
	free_struct.c \

BUILT_IN = cd_cmd.c \
	echo_cmd.c \
	env_cmd.c \
	exit_cmd.c \
	export_cmd.c \
	pwd_cmd.c \
	unset_cmd.c \
	debug.c \

SIGNAL = signal.c \

SRC = $(addprefix $(PARSING_DIR), $(PARSING)) \
	$(addprefix $(EXEC_DIR), $(EXEC)) \
	$(addprefix $(FREE_DIR), $(FREE)) \
	$(addprefix $(BUILT_IN_DIR), $(BUILT_IN)) \
	$(addprefix $(SIGNAL_DIR), $(SIGNAL)) \

OBJ = main.o \
	$(PARSING:.c=.o) \
	$(EXEC:.c=.o) \
	$(BUILT_IN:.c=.o) \
	$(FREE:.c=.o) \
	$(SIGNAL:.c=.o) \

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

$(OBJ_DIR)%.o : $(SRC_DIR)$(BUILT_IN_DIR)%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) $< -c -o $@

$(OBJ_DIR)%.o : $(SRC_DIR)$(EXEC_DIR)%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) $< -c -o $@

$(OBJ_DIR)%.o : $(SRC_DIR)$(FREE_DIR)%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) $< -c -o $@

$(OBJ_DIR)%.o : $(SRC_DIR)$(SIGNAL_DIR)%.c | $(OBJ_DIR)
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
