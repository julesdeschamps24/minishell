#ifndef MINISHELL_H
#define MINISHELL_H

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>
#include "libft.h"
#include <readline/readline.h>
#include <readline/history.h>
#include <stdbool.h>
#include "tokenization.h"

#define WHITESPACE " \t \n \v \f \r"

typedef struct s_list t_list;

typedef struct s_list
{
    char *str;
    t_list *before;
    t_list *next;
}   t_list;

typedef struct s_data
{
    t_list *env;
}   t_data;

int	prompt_display(void);

/**Can be found in env_list.c */
void init_env_list(t_data *data, char **env);
void add_to_list(t_list **head, char **env);
t_list *ft_lstnew(const char *str);
void	ft_lstaddback(t_list **lst, t_list *new);
t_list	*ft_lstlast(t_list *lst);


/**Pour print les variables env dans la liste data-env */
void print_list(t_list *head);

int parsing(char *prompt);

//free 
void exit_msg(char *msg, void *ptr, int floor, int under_floor);
void free_tok(t_token *tok);

//utils
void is_operator(char c, t_token *tok);
char	**ft_split_args(char const *s);

#endif
