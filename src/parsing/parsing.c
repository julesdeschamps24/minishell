#include "error.h"
#include "libft.h"
#include "minishell.h"
#include "tokenization.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static t_tok_data	manage_par(char *prompt, int **i, t_tok_data data)
{
	int	first;
	int	last;

	first = 0;
	last = 0;
	data.type = PAR;
	while (prompt[**i])
	{
		data.len++;
		if (prompt[**i] == '(')
			first++;
		if (prompt[**i] == ')')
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

// void print_type(t_type type)
// {
// if(type == WORD)
// printf("WORD\n");
// if(type == OPERATOR)
// printf("OPERATOR\n");
// if(type == REDIRECTION)
// printf("REDIRECTION\n");
// if(type == PAR)
// printf("PAR\n");
// if(type == S_QUOTE)
// printf("S_QUOTE\n");
// if(type == D_QUOTE)
// printf("D_QUOTE\n");
// }

static t_tok_data	token_data(char *prompt, int *i)
{
	t_tok_data	data;
	t_type		now_type;

	init_token_data(&data, &i, prompt[*i]);
	if (data.state == PARENTHESES)
		data = manage_par(prompt, &i, data);
	while (prompt[*i] && data.type != PAR)
	{
		now_type = define_type(prompt[*i]);
		if ((now_type == S_QUOTE && data.state == S_QUOTE_STATE)
			|| (now_type == D_QUOTE && data.state == D_QUOTE_STATE))
			data.close = true;
		if (data.state == NORMAL && (now_type == S_QUOTE
				|| now_type == D_QUOTE))
			data.close = false;
		if ((ft_isspace(prompt[*i]) || (now_type == PAR || now_type == OPERATOR
					|| now_type == REDIRECTION)) && data.state == NORMAL
			&& (data.type == WORD || data.type == D_QUOTE
				|| data.type == S_QUOTE))
			break ;
		if ((data.type == OPERATOR || data.type == REDIRECTION)
			&& (data.len >= 2 || data.type != now_type))
			break ;
		data.state = define_state(prompt[*i], data.state);
		data.len++;
		(*i)++;
	}
	return (data);
}

int	parsing(char *prompt, t_data *tree)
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
			return (err_msg(MEM_ALLOC_MSG, NULL, 0, 0));
		if (append_token(str, &tok, data) == 1)
			return (err_msg(MEM_ALLOC_MSG, str, 2, 0));
		tok = last_token(tok);
		printf("%s\n", tok->content);
	}
	if (error_msg(tok, tree) == 0)
		return (tree_setup(tok->head, tree));
	return (1);
}
