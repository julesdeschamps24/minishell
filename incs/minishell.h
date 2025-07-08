/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <adrouin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:37:55 by adrouin           #+#    #+#             */
/*   Updated: 2025/06/27 16:28:17 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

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

extern int			g_status_signal;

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
	int				fd_r;
	bool			is_ambigous;
	bool			empty_cmd;
	bool			is_exit;
	bool			is_here_doc;
	bool			heredoc_expand;
	bool			is_append;
	bool			is_near_pipe;
	bool			is_in_outfile;
	bool			is_in_infile;
	bool			first_pipe;
	int				code_exit;
	pid_t			pid_child;
	char			*infile;
	char			*outfile;
	pid_t			pid;
	int				fd_w;
	int				fd_to_close;
	int				last_fd;
	t_cat			cat;
	struct s_tds	*right_root;
	struct s_tds	*left_root;
}					t_tds;

typedef struct s_data
{
	char			**env;
	char			**safe_env;
	char			*path;
	char			**built_in_name;
	int				exit_code;
	char			*old_pwd;
	char			*pwd;
	bool			is_unset;
	bool			is_op;
	bool			is_error_exec;
	bool			is_env;
	t_tds			*tds;
}					t_data;

typedef void		(*t_manager_func)(t_tds *, t_data *);
typedef void		(*t_manager_built_in)(t_tds *, t_data *);

// Init
int					init_data(t_data *data, char **env, int i);
// int					handle_command(char *prompt, t_data *data);
int					handle_command(char *input, t_data *data, bool malloc);

// central_parsing
int					central_parsing(char *prompt, t_data *tree, int i);

// syntax_checker
int					syntax_checker(t_token *tok, t_data *data);

int					prompt_display(t_data *data);

int					parsing(char *prompt, t_data *data);

// utils
t_token				*last_token(t_token *tok);
int					append_token(char *content, t_token **tok, t_tok_data data);
t_token				*first_token(t_token *tok);
t_state				define_state(char c, int state);
t_type				define_type(char c);
int					check_unclosed(t_token *tok, int valid);
int					check_first_tok(t_token *tok, int valid);
int					assign_sub(t_token *tok, int valid);
int					tree_setup(t_token *args, t_data *data);
int					init_tds(t_data *data, t_token *tok);
char				*full_path(char *s, char *tmp);

// void printTree(t_token *root, int level);
void				ft_wait_pid(t_tds *tds, t_data *data);
t_token				*built_tree(t_token *head, t_token *tail);
t_token				*duplicate_operat(t_token *oper);
t_token				*lowest_token(t_token *node, t_token *tail, int min,
						t_token *lowest);
int					get_type(t_token *node);
int					ft_lstsize(t_token *lst);
int					tds_exec(t_tds *node, t_data *data);
t_tds				*set_redirection(t_tds *tds, t_data *data, t_tds *start);

// manage part
void				manage_pipe(t_tds *tds, t_data *data);
void				manage_or(t_tds *tds, t_data *data);
void				manage_and(t_tds *tds, t_data *data);
void				manage_infile(t_tds *tds, t_data *data);
void				manage_outfile(t_tds *tds, t_data *data);
void				manage_here_doc(t_tds *tds, t_data *data);
void				manage_built_in(t_tds *tds, t_data *data);
void				manage_cmd(t_tds *tds, t_data *data);
void				manage_append(t_tds *tds, t_data *data);
// Check_path.c
char				*check_path_env(char *cmd, t_data *data, int *no_path);
char				*find_valid_path(char *cmd, char **part_path);
char				*check_path(char *cmd, t_data *data);
int					do_access(char *path, char *cmd);

// built_in
bool				is_built_in(t_tds *tds, t_data *data);
void				pwd_cmd(t_data *data, t_tds *tds);
void				unset_cmd(t_tds *tds, t_data *data);
void				env_cmd(t_tds *tds, t_data *data);
void				echo_cmd(t_tds *tds);
void				cd_cmd(t_data *data, t_tds *tds);
int					set_home(t_data *data, char path[PATH_MAX]);
bool				exit_cmd(t_tds *tds, t_data *data);
bool				export_cmd(t_tds *tds, t_data *data);
bool				insert_str(t_data *data, char *str);
int					do_replace_p(t_data *data, char *str, int j, int i);
int					do_replace_np(t_data *data, char *str, int j, int i);
bool				replace_str(t_data *data, char *str);
bool				is_already_in(char **env, char *str);
bool				is_already_in_comp(char *str, char *env, int i,
						int count_p);
int					change_env_pwd(t_data *data, int i);
int					change_env_oldpwd(t_data *data, int i);
int					check_stat(char *full_path, int ret);
void				exit_close(t_tds *tds, int stdint, int stdout);
int					update_env(t_data *data);
void				built_in_with_pipe(t_data *data, t_tds *tds, char *path);

// ll_tds
t_tds				*new_tds(void);
int					create_tds(t_tds *tds, t_token *start, t_token *end);
t_token				*add_cmd(t_tds *new, t_token *args, int size, int k);
t_token				*add_operator(t_tds *new, t_token *args, t_cat op);
t_token				*assign_redirection(t_tds *new, t_token *args,
						t_subtype sub);
void				ft_wait_pid(t_tds *tds, t_data *data);

void				free_array(char **array);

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
t_env_expand		init_expand(char *str, int i);
void				no_dollar_condition(char *str, char *old_str, int *i,
						int *j);
void				remove_quotes(char *str, t_state state, int i, int j);

// expand_var
int					name_size(char *str);
int					manage_env_expend(t_tds *head, t_data *data);
int					content_size(char *env_name, t_data *data, int name_size,
						t_state state);
int					size_full_str(char *str, t_data *data);
int					which_var(char *name, t_data *data, int name_size);

// binary_tree
bool				cmd_in(t_token *start);
t_token				*update_token(t_token *args, int i);
bool				cmd_in(t_token *start);
int					redirection_counter(t_token *start);
int					init_parenthesis(t_tds *tds, t_token *token);

// ambigous manager
int					ambigous_manager(t_tds *tds);
bool				is_in_cmd_root(t_cat cat);

// wildcard

void				manage_parenthesis(t_tds *tds, t_data *data);

bool				is_no_cmd(t_tds *tds);

int					subshell(char *str, t_data *data, t_tds *tds);
bool				change_fd(t_tds *tds);

void				sig_init_heredoc(void);
void				signal_init(int mode);
bool				is_redirection(t_cat cat);
void				path_pointer(t_data *data);
void				reset_signals_child(void);
void				parent_sigint_control(void);

// redir
void				update_outfile_ass(t_tds *tds, t_tds *last);
void				update_infile_ass(t_tds *tds, t_tds *last, t_tds *start);
void				update_cmd_open_flag(t_tds *tds);

// cmd
void				close_unused_fd(t_tds *tds, t_tds *head);
void				close_process(t_tds *tds, char *path);
void				check_return_status(t_tds *tds, int status);
void				print_error(char *ref, char *msg);
int					wait_child(t_tds *tds);

// pipe_utils
void				update_following_pipe(t_tds *tds);
void				check_return_status(t_tds *tds, int status);
int					wait_child(t_tds *tds);
t_tds				*find_last_pipe(t_tds *tds, t_tds *head, t_tds *last_pipe);
void				wait_last_process(t_tds *tds, t_data *data);

#endif
