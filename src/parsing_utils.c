#include "error.h"
#include "minishell.h"
#include "tokenization.h"

t_type	define_type(char c)
{
	if (c == '|' || c == '&')
		return (OPERATOR);
	if (c == '<' || c == '>')
		return (REDIRECTION);
	if (c == '(' || c == ')')
		return (PAR);
	if (c == '\'')
		return (SIMPLE_QUOTES);
	if (c == '"')
		return (DOUBLE_QUOTES);
	if (c != '\0')
		return (WORD);
	else
		return (T_NULL);
}

t_state	define_state(char c, int state)
{
	if (state == NORMAL || state == S_NULL)
	{
		if (c == '"')
			return (DOUBLE_QUOTE);
		if (c == '\'')
			return (SIMPLE_QUOTE);
		if (c == '(' || c == ')')
			return (PARENTHESES);
		return (NORMAL);
	}
	if (state == SIMPLE_QUOTE)
		return (SIMPLE_QUOTE);
	if (state == DOUBLE_QUOTE)
		return (DOUBLE_QUOTE);
	if (state == PARENTHESES)
		return (PARENTHESES);
	return (S_NULL);
}
