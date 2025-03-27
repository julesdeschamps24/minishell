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

typedef struct s_list
{
	char			*str;
	struct s_list	*before;
	struct s_list	*next;
}					t_list;

typedef struct s_data
{
	t_list			*env;
}					t_data;

int					prompt_display(void);

/**Can be found in env_list.c */
void				init_env_list(t_data *data, char **env);
void				add_to_list(t_list **head, char **env);
t_list				*ft_lstnew(const char *str);
void				ft_lstaddback(t_list **lst, t_list *new);
t_list				*ft_lstlast(t_list *lst);

/**Pour print les variables env dans la liste data-env */
void				print_list(t_list *head);

int				parsing(char *prompt);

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
int error_msg(t_token *tok);
int	check_first_tok(t_token *tok, int valid);
int	assign_sub(t_token *tok, int valid);
void binary_tree(t_token *args);

#endif
