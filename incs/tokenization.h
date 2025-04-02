#ifndef TOKENIZATION_H
# define TOKENIZATION_H

#include "stdbool.h"

typedef enum s_type
{
	T_NULL,
	WORD,
	OPERATOR,
	REDIRECTION,
	PAR,
	SIMPLE_QUOTES,
	DOUBLE_QUOTES
}					t_type;

typedef enum s_state
{
	S_NULL,
	NORMAL,
	PARENTHESES,
	SIMPLE_QUOTE,
	DOUBLE_QUOTE
}					t_state;

typedef enum s_subtype
{
	SB_NULL,
	R_IN,
	R_OUT,
	HEREDOC,
	APPEND,
	PIPE,
	ELSE,
	AND
}	t_subtype;

typedef struct s_redir
{
	char **infiles;
	int	n_in;
	char **outfiles;
	int n_out;
	int *fds;
}		t_redir;

typedef struct s_par
{
	int				first_count;
	int				last_count;
}					t_par;

typedef struct s_tok_data
{
	int				start;
	int				len;
	bool 			close;
	t_type			type;
	t_state			state;
}					t_tok_data;

typedef struct s_token
{
	char			*content;
	char			**infiles;
	char 			**outfiles;
	int				fd_in;
	int 			fd_out;
	char 			*heredoc;
	/* peut avoir plusieurs heredoc*/
	bool 			close;
	t_state			state;
	t_type			type;
	t_subtype		subtype;
	struct s_token	*root_left;
	struct s_token	*root_right;
	struct s_token	*next;
	struct s_token	*prev;
	struct s_token	*head;
}					t_token;

#endif


cat ls  |echo || ls
