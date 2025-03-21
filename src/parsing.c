#include "error.h"
#include "libft.h"
#include "minishell.h"
#include "tokenization.h"
#include <readline/chardefs.h>
#include <stdio.h>
#include <stdlib.h>

static t_token	*last_token(t_token *tok)
{
	t_token	*it;

	it = tok;
	while (it->next != NULL)
		it = it->next;
	return (it);
}

static t_type	define_type(char c)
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

static t_state	define_state(char c, int state)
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

static t_tok_data	manage_par(char *prompt, int **i, t_tok_data data)
{
	int	first;
	int	last;

	first = 0;
	last = 0;
	data.type = PAR;
	while (prompt[**i])
	{
		if (prompt[**i] == '(')
			first++;
		if (prompt[**i] == ')')
			last++;
		data.len++;
		(**i)++;
		if (last >= first)
			break ;
	}
	return (data);
}

static t_tok_data	token_data(char *prompt, int *i)
{
	t_tok_data	data;
	t_type		now_type;

	if(prompt[*i] == '\0')
	data.len = 0;
	data.start = (*i);
	data.type = define_type(prompt[*i]);
	data.state = define_state(prompt[*i], 1);
	if (data.state == PARENTHESES)
		data = manage_par(prompt, &i, data);
	while (prompt[*i] && data.type != PAR)
	{
		(*i)++;
		data.len++;
		now_type = define_type(prompt[*i]);
		if ((ft_strchr(" \t\n\v\f\r", prompt[*i])  || data.type != now_type) && data.state == NORMAL)
			break ;
		if (data.type == now_type && data.state != NORMAL)
		{
			(*i)++;
			data.len++;
			break ;
		}
	}
	return (data);
}

static t_token	*new_token(char *content, t_tok_data data)
{
	t_token	*new;

	new = malloc(sizeof(t_token) * 1);
	if (!new)
		exit_msg(MEM_ALLOC_MSG, new, 0, 0);
	new->content = content;
	new->state = data.state;
	new->type = data.type;
	new->next = NULL;
	new->prev = NULL;
	return (new);
}

static void	append_token(char *content, t_token **tok, t_tok_data data)
{
	t_token	*new;
	t_token	*it;

	if (*tok == NULL)
		*tok = new_token(content, data);
	else
	{
		it = last_token(*tok);
		new = new_token(content, data);
		it->next = new;
		new->prev = it;
	}
}

int	parsing(char *prompt)
{
	int			i;
	char		*str;
	t_token		*tok;
	t_tok_data	data;

	i = 0;
	tok = NULL;
	while (prompt[i])
	{
		while (ft_strrchr(" ", prompt[i]) && prompt[i] != '\0')
			i++;
		if(prompt[i] == '\0')
			break;
		data = token_data(prompt, &i);
		str = ft_substr(prompt, data.start, data.len);
		if (!str)
			exit_msg(MEM_ALLOC_MSG, &data, 0, 0);
		append_token(str, &tok, data);
		tok = last_token(tok);
		printf("content: %s    ", tok->content);
		printf("type: %d |  ", tok->type);
		printf("state: %d\n", tok->state);
	}
	free_tok(tok);
}
