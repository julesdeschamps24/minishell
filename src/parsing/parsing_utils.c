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

bool	find_next_quote(char *str, int *i, char q_type)
{
	(*i)++;
	while (str[*i])
	{
		if (str[*i] == q_type)
			return (true);
		(*i)++;
	}
	return (false);
}

int	quotes_check(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == '\'')
		{
			if (find_next_quote(str, &i, '\'') == false)
				return (1);
		}
		if (str[i] == '"')
		{
			if (find_next_quote(str, &i, '"') == false)
				return (1);
		}
		i++;
	}
	return (0);
}

int	check_unclosed(t_token *tok, int valid)
{
	if (valid == 1)
		return (1);
	printf("%s\n", tok->content);
	if (tok->close == false)
	{
		if (tok->type == PAR)
			ft_printf_err("%s", UNCLOSED_PAR);
		return (1);
	}
	if (quotes_check(tok->content) == 1)
	{
		ft_printf_err("%s", UNCLOSED_QUOTE);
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
	else
		return (WORD);
}

t_state	define_state(char c, int state)
{
	if (state == NORMAL)
	{
		if (c == '(' || c == ')')
			return (PARENTHESES);
		return (NORMAL);
	}
	else
		return (PARENTHESES);
}
