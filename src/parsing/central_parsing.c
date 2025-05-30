/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   central_parsing.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:46:06 by adrouin           #+#    #+#             */
/*   Updated: 2025/05/30 16:46:07 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "error.h"
#include "free.h"
#include "libft.h"
#include "minishell.h"
#include "tokenization.h"

static t_tok_data	manage_par(char *input, int **i, t_tok_data data)
{
	int	first;
	int	last;

	first = 0;
	last = 0;
	data.type = PAR;
	while (input[**i])
	{
		data.len++;
		if (input[**i] == '(')
			first++;
		if (input[**i] == ')')
			last++;
		(**i)++;
		if (last == first)
		{
			data.close = true;
			data.start += 1;
			data.len -= 3;
			break ;
		}
		if (last > first)
			break ;
	}
	return (data);
}

static void	init_token_data(t_tok_data *data, int **i, char c)
{
	(*data).len = 1;
	(*data).start = (**i);
	(*data).type = define_type(c);
	(*data).state = define_state(c, NORMAL);
	if ((*data).state != PARENTHESES)
		(**i)++;
	if ((*data).state != NORMAL)
		(*data).close = false;
	else
		(*data).close = true;
}

static int	break_conditions(char c, t_type now_type, t_tok_data data)
{
	if ((ft_isspace(c) || (now_type == PAR || now_type == OPERATOR
				|| now_type == REDIRECTION)) && data.state == NORMAL
		&& (data.type == WORD || data.type == D_QUOTE || data.type == S_QUOTE))
		return (1);
	if ((data.type == OPERATOR || data.type == REDIRECTION) && (data.len >= 2
			|| data.type != now_type))
		return (1);
	return (0);
}

static t_tok_data	token_data(char *input, int *i)
{
	t_tok_data	data;
	t_type		now_type;

	init_token_data(&data, &i, input[*i]);
	if (data.state == PARENTHESES)
		data = manage_par(input, &i, data);
	while (input[*i] && data.type != PAR)
	{
		now_type = define_type(input[*i]);
		if ((now_type == S_QUOTE && data.state == S_QUOTE_STATE)
			|| (now_type == D_QUOTE && data.state == D_QUOTE_STATE))
			data.close = true;
		if (data.state == NORMAL && (now_type == S_QUOTE
				|| now_type == D_QUOTE))
			data.close = false;
		if (break_conditions(input[*i], now_type, data) == 1)
			break ;
		data.state = define_state(input[*i], data.state);
		data.len++;
		(*i)++;
	}
	return (data);
}

int	central_parsing(char *input, t_data *tree, int i)
{
	char		*str;
	t_token		*tok;
	t_tok_data	data;

	tok = NULL;
	while (input[i])
	{
		while (ft_isspace(input[i]) == true && input[i] != '\0')
			i++;
		if (input[i] == '\0')
			break ;
		data = token_data(input, &i);
		str = ft_substr(input, data.start, data.len);
		if (!str)
			return (error_msg(MEM_ALLOC_MSG, NULL, 0));
		if (append_token(str, &tok, data) == 1)
			return (error_msg(MEM_ALLOC_MSG, str, 2));
		tok = last_token(tok);
	}
	if (syntax_checker(tok, tree) == 1)
		return (error_msg(NULL, tok->head, 3));
	if (tree_setup(tok->head, tree) == 1)
		return (error_msg(NULL, tree, 1));
	free_token(tok->head);
	return (0);
}
