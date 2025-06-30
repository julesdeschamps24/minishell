/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_checker.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:46:41 by adrouin           #+#    #+#             */
/*   Updated: 2025/05/30 16:46:41 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "error.h"
#include "libft.h"
#include "minishell.h"
#include "tokenization.h"

static int	assign_redir(t_token *tok, int valid)
{
	if (valid == 1)
		return (1);
	if (tok->type == REDIRECTION)
	{
		if (ft_strncmp(tok->content, ">>", 2) == 0)
			tok->subtype = APPEND;
		else if (ft_strncmp(tok->content, "<<", 2) == 0)
			tok->subtype = HEREDOC;
		else if (tok->content[0] == '<' && tok->content[1] == '\0')
			tok->subtype = R_IN;
		else if (tok->content[0] == '>' && tok->content[1] == '\0')
			tok->subtype = R_OUT;
		else
		{
			ft_printf_err("syntax error near unexpected token '%c'\n",
				tok->content[1]);
			return (1);
		}
	}
	return (0);
}

static int	check_next_tok(t_token *tok, int valid)
{
	if (valid == 1)
		return (1);
	if (tok->type == REDIRECTION && (tok->next->type == REDIRECTION
			|| tok->next->type == OPERATOR))
	{
		ft_printf_err("syntax error near unexpected token '%s'\n",
			tok->next->content);
		return (1);
	}
	if (tok->type == OPERATOR && tok->next->type == OPERATOR)
	{
		ft_printf_err("syntax error near unexpected token '%s'\n",
			tok->next->content);
		return (1);
	}
	if (tok->type == REDIRECTION && tok->next->type == PAR)
	{
		ft_printf_err("syntax error near unexpected token '('\n");
		return (1);
	}
	return (0);
}

static int	check_last_tok(t_token *tok, int valid)
{
	if (valid == 1)
		return (1);
	if (tok->type == REDIRECTION || tok->type == OPERATOR)
	{
		if (tok->type == REDIRECTION)
			ft_printf_err("syntax error near unexpected token 'newline'\n");
		if (tok->type == OPERATOR)
			ft_printf_err("syntax error near unexpected token '%s'\n",
				tok->content);
		return (1);
	}
	return (0);
}

int	assign_sub(t_token *tok, int valid)
{
	if (valid == 1)
		return (1);
	if (tok->type == OPERATOR)
	{
		if (ft_strncmp(tok->content, "&&", 2) == 0)
			tok->subtype = AND;
		else if (ft_strncmp(tok->content, "||", 2) == 0)
			tok->subtype = ELSE;
		else if (tok->content[0] == '|' && tok->content[1] == '\0')
			tok->subtype = PIPE;
		else
		{
			ft_printf_err("syntax error near unexpected token '%c'\n",
				tok->content[0]);
			return (1);
		}
	}
	valid = assign_redir(tok, valid);
	return (valid);
}

int	syntax_checker(t_token *tok, t_data *data)
{
	int	valid;

	valid = 0;
	if (tok == NULL)
		return (1);
	tok = tok->head;
	if (tok != NULL)
		valid = check_first_tok(tok, valid);
	while (tok != NULL && valid == 0)
	{
		valid = assign_sub(tok, valid);
		valid = check_unclosed(tok, valid);
		if (tok->next != NULL && (tok->type == OPERATOR
				|| tok->type == REDIRECTION))
			valid = check_next_tok(tok, valid);
		if (tok->next == NULL)
			valid = check_last_tok(tok, valid);
		tok = tok->next;
	}
	if (valid == 1)
		data->exit_code = 2;
	return (valid);
}
