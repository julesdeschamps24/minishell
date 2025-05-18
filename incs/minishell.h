#ifndef MINISHELL_H
# define MINISHELL_H

# include "libft.h"
# include "tokenization.h"
# include <errno.h>
# include <fcntl.h>
# include <linux/limits.h>
# include <readline/history.h>
# include <readline/readline.h>
# include <signal.h>
# include <stdbool.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/stat.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <unistd.h>

extern int			status_signal;

typedef struct s_heredoc_data
{
	char *input;
	struct s_heredoc_data *next;
}			t_heredoc_data;

typedef struct s_env_expand
{
	char			*str;
	char			*var;
	int				i;
}					t_env_expand;

typedef enum s_cat
{
	IS_CMD,
	IS_PIPE,
	IS_OR,
	IS_AND,
	IS_INFILE,
	IS_OUTFILE,
	IS_HEREDOC,
	IS_PARENTHESIS,
	IS_APPEND
}					t_cat;

typedef struct s_tds
{
	char			*cmd;
	char			**arg;
	t_heredoc_data  *hd_data;
	int				fd_r;
	bool			is_ambigous;
	bool			already_print;
	bool			is_exit;
	bool			is_here_doc;
	bool			heredoc_expand;
	bool			is_near_pipe;
	bool			is_in_outfile;
	bool			is_in_infile;
	bool 			is_first_pipe;
	int				code_exit;
	char			*infile;
	char			*outfile;
	pid_t			pid;
	int				fd_w;
	int 			fd_to_close;
	t_cat			cat;
	struct s_tds	*right_root;
	struct s_tds	*left_root;
}					t_tds;

typedef struct s_data
{
	char **env;
	char **safe_env;
	char *path;
	char **built_in_name;
	int exit_code;
	char *old_pwd;
	char *pwd;
	bool is_op;
	bool is_error_exec;
	bool is_env;
	t_tds *tds;
}					t_data;

typedef void		(*manager_func)(t_tds *, t_data *);
typedef void		(*manager_built_in)(t_tds *, t_data *);

// Init
int					init_env(t_data *data, char **env);
bool				init_data(t_data *data);
int handle_command(char *prompt, t_data *data);

// central_parsing
int					central_parsing(char *prompt, t_data *tree, int i);

// syntax_checker
int					syntax_checker(t_token *tok, t_data *data);

int					prompt_display(t_data *data);

int					parsing(char *prompt, t_data *data);

// free
void				exit_msg(char *msg, void *ptr, int floor, int under_floor);
void				free_token(t_token *tok);

// utils
t_token				*last_token(t_token *tok);
int					append_token(char *content, t_token **tok, t_tok_data data);
t_token				*first_token(t_token *tok);
t_state				define_state(char c, int state);
t_type				define_type(char c);
int					check_unclosed(t_token *tok, int valid);
int					error_msg(t_token *tok, t_data *data);
int					check_first_tok(t_token *tok, int valid);
int					err_msg(char *msg, void *ptr, int floor);
int					assign_sub(t_token *tok, int valid);
int					tree_setup(t_token *args, t_data *data);
int					init_tds(t_data *data, t_token *tok);
// void printTree(t_token *root, int level);
void				ft_wait_pid(t_tds *tds, t_data *data);
t_token				*built_tree(t_token *head, t_token *tail);
t_token				*duplicate_operat(t_token *oper);
t_token				*lowest_token(t_token *node, t_token *tail, int min,
						t_token *lowest);
int					get_type(t_token *node);
int					ft_lstsize(t_token *lst);
int					tds_exec(t_tds *node, t_data *data);

// manage part
void				manage_pipe(t_tds *tds, t_data *data);
void				manage_or(t_tds *tds, t_data *data);
void				manage_and(t_tds *tds, t_data *data);
void				manage_infile(t_tds *tds, t_data *data);
void				manage_outfile(t_tds *tds, t_data *data);
void				manage_here_doc(t_tds *tds, t_data *data);
void				manage_built_in(t_tds *tds, t_data *data);
void				manage_cmd(t_tds *tds, t_data *data);
// Check_path.c
char				*check_path_env(char *cmd, t_data *data, int *no_path);
char				*find_valid_path(char *cmd, char **part_path);
char				*check_path(char *cmd, t_data *data);
int					do_access(char *path, char *cmd);

// built_in
bool				is_built_in(t_tds *tds, t_data *data);
void				pwd_cmd(void);
void				unset_cmd(t_tds *tds, t_data *data);
void	env_cmd(t_tds *tds, t_data *data); // ok
void	echo_cmd(t_tds *tds);              // ok
void	cd_cmd(t_data *data, t_tds *tds);  // ok
bool	exit_cmd(t_tds *tds, t_data *data); // ok
bool				export_cmd(t_tds *tds, t_data *data);
bool insert_str(t_data *data, char *str);
int do_replace(t_data *data, char *str, int j, int i, int count_p);
bool replace_str(t_data *data, char *str);

// free
void				free_data(t_data *data);
void				free_tds(t_tds *head);

// ll_tds
t_tds				*new_tds(void);
int					create_tds(t_tds *tds, t_token *start, t_token *end);
t_token	*add_cmd(t_tds *new, t_token *args, int size, int k);
t_token				*add_operator(t_tds *new, t_token *args, t_cat op);
t_token				*assign_redirection(t_tds *new, t_token *args, t_subtype sub);
void				ft_wait_pid(t_tds *tds, t_data *data);

void				signal_init(void);
void				free_array(char **array);
void				exec_free(t_data *data);

// expand_var
int					name_size(char *str);
int					manage_env_expend(t_tds *head, t_data *data);
int					content_size(char *env_name, t_data *data, int name_size,
						t_state state);
int					size_full_str(char *str, t_data *data);
int					which_var(char *name, t_data *data, int name_size);
int					expand_monitoring(t_tds *head, t_data *data);
int					convert_dollar_to_env(char **str, t_data *data, t_cat cat,
						t_tds *tds);
void				remove_quotes(char *str, t_state state, int i, int j);
char				*fill_str(char *old_str, int size, t_data *data,
						t_state state);
t_env_expand	init_expand(char *str, int i);
void	no_dollar_condition(char *str, char *old_str, int *i, int *j);
void	remove_quotes(char *str, t_state state, int i, int j);

//expand_var
int name_size(char *str);
int manage_env_expend(t_tds *head, t_data *data);
int content_size(char *env_name, t_data *data, int name_size, t_state state);
int size_full_str(char *str, t_data *data);
int which_var(char *name, t_data *data, int name_size);

// to rm
void				print_tds(t_tds *tds);
void				print_tds(t_tds *tds);
void				print_cat(t_cat cat);
void	print_array(char **array);

// binary_tree
bool				cmd_in(t_token *start);
t_token				*update_token(t_token *args, int i);
bool	cmd_in(t_token *start);
int	redirection_counter(t_token *start);
int	init_parenthesis(t_tds *tds, t_token *token);

//ambigous manager
int	ambigous_manager(t_tds *tds);
bool	is_in_cmd_root(t_cat cat);
void	additional_tds_data(t_tds *tds);

//wildcard

void manage_parenthesis(t_tds *tds, t_data *data);

bool is_no_cmd(t_tds *tds);

int	subshell(char *str, t_data *data, t_tds *tds);

#endif
