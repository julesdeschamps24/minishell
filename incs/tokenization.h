#ifndef TOKENIZATION_H
# define TOKENIZATION_H

typedef enum s_type
{
	T_NULL ,
	WORD ,
	OPERATOR ,
	REDIRECTION ,
	PAR ,
	SIMPLE_QUOTES ,
	DOUBLE_QUOTES 
}			t_type;

typedef enum s_state
{
	S_NULL = 0,
	NORMAL = 1,
	PARENTHESES = 2, 
	SIMPLE_QUOTE = 3,
	DOUBLE_QUOTE = 4
}			t_state;

typedef struct s_token
{
	char *content;
	t_state state;
	t_type	type;
	struct s_token *next;
	struct s_token *prev;
}			t_token;

#endif
