NAME = minishell

CC = cc -g
CFLAGS = -Wall -Wextra -Werror -I incs -I libft
LDFLAGS = -lreadline

LIBFT_DIR = libft/
SRC_DIR = src/
PARSING_DIR = parsing/
BINARY_DIR = binary_tree/
EXPAND_DIR = expand/
EXEC_DIR = exec/
FREE_DIR = free/
BUILT_IN_DIR = built_in/
SIGNAL_DIR = signal/
OBJ_DIR = obj/
LIBFT = $(LIBFT_DIR)libft.a

PARSING = init_data.c \
	ll_token.c \
	syntax_checker.c \
	parsing_utils.c \
	central_parsing.c \
	prompt.c \
	handle_command.c 

BINARY_TREE = binary_tree_setup.c \
	tree_init.c \
	setup_utils.c \
	ll_tds.c \
	parenthesis.c 

EXPAND = expander.c \
	size_for_env.c \
	heredoc_expand.c \
	var_manager.c \
	expand_utils.c \
	additional_expand_data.c \
	delete_ambigous.c \
	wildcard_utils.c \
	wildcard_init.c \
	wildcard_manager.c \
	restore_tds_wildcards.c \
	split_wildcards_in_token.c \
	fill_files.c \
	pattern_algo.c \
	redirection_dispatch.c \
	ambigous_checker.c \
	check_empty_var.c

EXEC = tds_exec.c \
	manage_infile.c \
	manage_outfile.c \
	manage_cmd.c \
	manage_and.c \
	manage_pipe.c \
	manage_or.c \
	manage_built_in.c \
	manage_append.c \
	here_doc.c \
	check_path.c \
	assign_redirection.c \
	modif_redirection.c \
	close_fd_in_cmd.c \
	pipe_utils.c \
	subshell.c 

FREE = exit_free.c \
	free_struct.c 

BUILT_IN = cd_cmd.c \
	echo_cmd.c \
	env_cmd.c \
	exit_cmd.c \
	exit_utils.c \
	export_cmd.c \
	exp_replace_insert.c \
	pwd_cmd.c \
	unset_cmd.c \
	update_fd.c \
	cd_utils.c 

SIGNAL = signal.c \
		 child_signal.c 

SRC = $(addprefix $(PARSING_DIR), $(PARSING)) \
	$(addprefix $(BINARY_DIR), $(BINARY_TREE)) \
	$(addprefix $(EXPAND_DIR), $(EXPAND)) \
	$(addprefix $(EXEC_DIR), $(EXEC)) \
	$(addprefix $(FREE_DIR), $(FREE)) \
	$(addprefix $(BUILT_IN_DIR), $(BUILT_IN)) \
	$(addprefix $(SIGNAL_DIR), $(SIGNAL)) \

OBJ = main.o \
	$(PARSING:.c=.o) \
	$(BINARY_TREE:.c=.o) \
	$(EXPAND:.c=.o) \
	$(EXEC:.c=.o) \
	$(BUILT_IN:.c=.o) \
	$(FREE:.c=.o) \
	$(SIGNAL:.c=.o) \

SRCS += src/main.c \
	$(addprefix $(SRC_DIR), $(SRC))

OBJS = $(addprefix $(OBJ_DIR), $(OBJ))

all: print-logo $(NAME)

print-logo:
	@echo ' _____________________________________________________________________ '
	@echo '/                                                                      \'
	@echo '|                           ##                ##                       |'
	@echo '|                                                                      |'
	@echo '|     ___        ##  ##    ###     #####     ###    #==ooO=====Ooo==#  |'
	@echo '|    /\#/\       #######    ##     ##  ##     ##    #   \\(o o)//   #  |'
	@echo '|   /(o o)\      ## # ##    ##     ##  ##     ##   --------(_)-------- |'
	@echo '|ooO--(_)--Ooo-  ##   ##    ##     ##  ##     ##          JULES        |'
	@echo '|   AMAURY       ##   ##   ####    ##  ##    ####                      |'
	@echo '|                                                                      |'
	@echo '\______________________________________________________________________/'





$(NAME): $(OBJS) $(LIBFT)
	@echo "🔧 Linking objects..."
	@$(CC) $(CFLAGS) $(LDFLAGS) $(OBJS) $(LIBFT) -o $(NAME)
	@echo "✅ Compilation réussie : $(NAME)"

$(OBJ_DIR)main.o: $(SRC_DIR)main.c | $(OBJ_DIR)
	@if [ ! -f $(OBJ_DIR)main.done ]; then echo "📦 Compiling: main..."; touch $(OBJ_DIR)main.done; fi
	@$(CC) $(CFLAGS) $< -c -o $@

$(OBJ_DIR)%.o : $(SRC_DIR)$(PARSING_DIR)%.c | $(OBJ_DIR)
	@if [ ! -f $(OBJ_DIR)parsing.done ]; then echo "📦 Compiling: parsing..."; touch $(OBJ_DIR)parsing.done; fi
	@$(CC) $(CFLAGS) $< -c -o $@

$(OBJ_DIR)%.o : $(SRC_DIR)$(BINARY_DIR)%.c | $(OBJ_DIR)
	@if [ ! -f $(OBJ_DIR)parsing.done ]; then echo "📦 Compiling: binary_tree..."; touch $(OBJ_DIR)parsing.done; fi
	@$(CC) $(CFLAGS) $< -c -o $@

$(OBJ_DIR)%.o : $(SRC_DIR)$(EXPAND_DIR)%.c | $(OBJ_DIR)
	@if [ ! -f $(OBJ_DIR)parsing.done ]; then echo "📦 Compiling: expand..."; touch $(OBJ_DIR)parsing.done; fi
	@$(CC) $(CFLAGS) $< -c -o $@

$(OBJ_DIR)%.o : $(SRC_DIR)$(BUILT_IN_DIR)%.c | $(OBJ_DIR)
	@if [ ! -f $(OBJ_DIR)built_in.done ]; then echo "📦 Compiling: built_in..."; touch $(OBJ_DIR)built_in.done; fi
	@$(CC) $(CFLAGS) $< -c -o $@

$(OBJ_DIR)%.o : $(SRC_DIR)$(EXEC_DIR)%.c | $(OBJ_DIR)
	@if [ ! -f $(OBJ_DIR)exec.done ]; then echo "📦 Compiling: exec..."; touch $(OBJ_DIR)exec.done; fi
	@$(CC) $(CFLAGS) $< -c -o $@

$(OBJ_DIR)%.o : $(SRC_DIR)$(FREE_DIR)%.c | $(OBJ_DIR)
	@if [ ! -f $(OBJ_DIR)free.done ]; then echo "📦 Compiling: free..."; touch $(OBJ_DIR)free.done; fi
	@$(CC) $(CFLAGS) $< -c -o $@

$(OBJ_DIR)%.o : $(SRC_DIR)$(SIGNAL_DIR)%.c | $(OBJ_DIR)
	@if [ ! -f $(OBJ_DIR)signal.done ]; then echo "📦 Compiling: signal..."; touch $(OBJ_DIR)signal.done; fi
	@$(CC) $(CFLAGS) $< -c -o $@

$(OBJ_DIR):
	@mkdir -p $(OBJ_DIR)

$(LIBFT):
	@echo "📚 Building libft..."
	@make -sC $(LIBFT_DIR) -j > /dev/null 2>&1

clean:
	@echo "🧹 Cleaning object files..."
	@rm -rf $(OBJ_DIR)
	@make fclean -sC $(LIBFT_DIR)
	@rm -f $(OBJ_DIR)/*.done
	@echo "✅ Clean finished!"

fclean: clean
	@make fclean -sC $(LIBFT_DIR)
	@rm -f $(NAME)
	@echo "✅ Fclean finished!"

run: all
	@./$(NAME) $(ARGS)

run2: all
	@valgrind --show-leak-kinds=all --leak-check=full --suppressions=valgrind.supp ./$(NAME) $(ARGS)

run3: all
	@valgrind --show-leak-kinds=all --leak-check=full --trace-children=yes --track-fds=yes --suppressions=valgrind.supp ./$(NAME) $(ARGS)

re: fclean all

.PHONY: all fclean clean run run2 run3 re print-logo
