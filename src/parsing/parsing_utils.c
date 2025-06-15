/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:46:30 by adrouin           #+#    #+#             */
/*   Updated: 2025/05/30 16:46:31 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "error.h"
#include "libft.h"
#include "minishell.h"
#include "tokenization.h"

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

static int	parenthesis_check(t_token *tok)
{
	if (tok->prev != NULL)
	{
		if (tok->prev->type != OPERATOR || ft_strncmp(tok->prev->content, "|",
				2) == 0)
		{
			ft_printf_err("%s", WRONG_PAR);
			return (1);
		}
	}
	if (tok->next != NULL)
	{
		if (tok->next->type != OPERATOR || ft_strncmp(tok->prev->content, "|",
				2) == 0)
		{
			ft_printf_err("%s", WRONG_PAR);
			return (1);
		}
	}
	if (tok->content[0] == '\0')
	{
		ft_printf_err("%s", WRONG_PAR);
		return (1);
	}
	return (0);
}

int	check_unclosed(t_token *tok, int valid)
{
	if (valid == 1)
		return (1);
	if (tok->close == false && tok->state != NORMAL)
	{
		if (tok->type == PAR)
			ft_printf_err("%s", UNCLOSED_PAR);
		else
			ft_printf_err("%s", UNCLOSED_QUOTE);
		return (1);
	}
	if (tok->state == PARENTHESES)
		return (parenthesis_check(tok));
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
	else if (state == S_QUOTE_STATE && c != '\'')
		return (S_QUOTE_STATE);
	else if (state == D_QUOTE_STATE && c == '"')
		return (NORMAL);
	else
		return (D_QUOTE_STATE);
}
