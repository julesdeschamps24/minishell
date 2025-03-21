#ifndef TOKENIZATION_H
# define TOKENIZATION_H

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

typedef struct s_par
{
	int				first_count;
	int				last_count;
}					t_par;

typedef struct s_tok_data
{
	int				start;
	int				len;
	t_type			type;
	t_state			state;
}					t_tok_data;

typedef struct s_token
{
	char			*content;
	t_state			state;
	t_type			type;
	struct s_token	*next;
	struct s_token	*prev;
}					t_token;

#endif
