#include "error.h"
#include "minishell.h"
#include "tokenization.h"
#include <stdio.h>

int	check_first_tok(t_token *tok, int valid)
{
	valid = assign_sub(tok, valid);
	if (tok->type == OPERATOR)
	{
		if (valid == 0)
			ft_printf_err("syntax error near unexpected token '%s'\n",
				tok->content);
		return (1);
	}
	return (valid);
}

int	check_unclosed(t_token *tok, int valid)
{
	if (valid == 1)
		return (1);
	if (tok->close == false && tok->state != NORMAL)
	{
		if (tok->type == PAR)
			ft_printf_err("%s", UNCLOSED_PAR);
		if (tok->type == S_QUOTE || tok->type == D_QUOTE)
			ft_printf_err("%s", UNCLOSED_QUOTE);
		return (1);
	}
	if(tok->content != NULL && tok->state == PARENTHESES)
	{
		ft_printf_err("syntax error near unexpected token ')'\n");
		return (1);
	}
	return (0);
}

t_type	define_type(char c)
{
	if (c == '|' || c == '&')
		return (OPERATOR);
	if (c == '<' || c == '>')
		return (REDIRECTION);
	if (c == '(' || c == ')')
		return (PAR);
	if (c == '\'')
		return (S_QUOTE);
	if (c == '"')
		return (D_QUOTE);
	else
		return (WORD);
}

t_state	define_state(char c, int state)
{
	if (state == NORMAL)
	{
		if (c == '"')
			return (D_QUOTE_STATE);
		if (c == '\'')
			return (S_QUOTE_STATE);
		if (c == '(' || c == ')')
			return (PARENTHESES);
		return (NORMAL);
	}
	if (state == S_QUOTE_STATE && c == '\'')
		return (NORMAL);
	else if(state == S_QUOTE_STATE && c != '\'')
		return (S_QUOTE_STATE);
	else if (state == D_QUOTE_STATE && c == '"')
		return (NORMAL);
	else 
		return (D_QUOTE_STATE);
}
