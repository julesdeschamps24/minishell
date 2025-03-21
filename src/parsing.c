#include "error.h"
#include "libft.h"
#include "minishell.h"
#include "tokenization.h"
#include <readline/chardefs.h>
#include <stdio.h>
#include <stdlib.h>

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
		if ((ft_strchr(" \t\n\v\f\r", prompt[*i]) || data.type != now_type)
			&& data.state == NORMAL)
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
		if (prompt[i] == '\0')
			break ;
		data = token_data(prompt, &i);
		str = ft_substr(prompt, data.start, data.len);
		if (!str)
			exit_msg(MEM_ALLOC_MSG, &tok, 0, 0);
		append_token(str, &tok, data);
		if (!tok)
			free(str);
		tok = last_token(tok);
		printf("content: %s    ", tok->content);
		printf("type: %d |  ", tok->type);
		printf("state: %d\n", tok->state);
	}
	free_tok(tok);
}
