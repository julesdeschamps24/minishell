#ifndef MINISHELL_H
# define MINISHELL_H

# include "libft.h"
# include "tokenization.h"
# include "binary_tree.h"
# include <fcntl.h>
# include <readline/history.h>
# include <readline/readline.h>
# include <stdbool.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <unistd.h>
# include <sys/wait.h>

typedef struct s_list
{
	char			*str;
	struct s_list	*before;
	struct s_list	*next;
}					t_list;

typedef struct s_tds
{
	char *content;
	struct s_tds *right_root;
	struct s_tds *left_root;
}					t_tds;

typedef struct s_data
{
	t_list			*env;
	t_tds *tds;
}					t_data;

int					prompt_display(t_data *data);

/**Can be found in env_list.c */
void				init_env_list(t_data *data, char **env);
void				add_to_list(t_list **head, char **env);
t_list				*ft_lstnew(const char *str);
void				ft_lstaddback(t_list **lst, t_list *new);
t_list				*ft_lstlast(t_list *lst);

/**Pour print les variables env dans la liste data-env */
void				print_list(t_list *head);

int				parsing(char *prompt, t_data *data);

// free
void				exit_msg(char *msg, void *ptr, int floor, int under_floor);
void				free_tok(t_token *tok);

// utils
t_token				*last_token(t_token *tok);
void				append_token(char *content, t_token **tok, t_tok_data data);
t_token	*first_token(t_token *tok);
t_state				define_state(char c, int state);
t_type				define_type(char c);
int	check_unclosed(t_token *tok, int valid);
int error_msg(t_token *tok, t_data *data);
int	check_first_tok(t_token *tok, int valid);
int	assign_sub(t_token *tok, int valid);
void tree_setup(t_token *args, t_data *data);
// void printTree(t_token *root, int level);
t_token *built_tree(t_token *head, t_token *tail);
t_token *duplicate_operat(t_token *oper);
t_token *lowest_token(t_token *node, t_token *tail, int min, t_token *lowest);
int get_type(t_token *node);
int	ft_lstsize(t_token *lst);
int tds_exec(t_token *node);

#endif
