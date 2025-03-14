#ifndef TOKENIZATION_H
# define TOKENIZATION_H

typedef enum s_token
{
	WHITE_SPACE = 0,
	WORD = 1,
	OPERATOR = 2,
	REDIRECTION = 3,
	PARENTHESES = 4
}			t_token;

typedef enum s_state
{
	NORMAL = 1,
	SIMPLE_QUOTE = 2,
	DOUBLE_QUOTE = 3
}			t_state;

typedef struct s_token_types
{
	t_state state;
	t_token	tok_type;
	char *content;
}			t_token_type;

#endif
