#include "error.h"
#include "libft.h"
#include "minishell.h"
#include "tokenization.h"
#include <readline/chardefs.h>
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
	if (data.state != PARENTHESES)
		return (data);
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
			data.len -= 2;
			break ;
		}
		if (last > first)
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
	data.close = false;
	data.type = define_type(prompt[*i]);
	data.state = define_state(prompt[*i], 1);
	data = manage_par(prompt, &i, data);
	while (prompt[*i] && data.type != PAR)
	{
		(*i)++;
		now_type = define_type(prompt[*i]);
		if (data.type == now_type && data.state != NORMAL)
		{
			data.close = true;
			data.start += 1;
			(*i)++;
			break ;
		}
		data.len++;
		if (((ft_strchr(" \t\n\v\f\r", prompt[*i]) || data.type != now_type)
				|| ((data.type == REDIRECTION || data.type == OPERATOR)
					&& data.len >= 2)) && data.state == NORMAL)
			break ;
	}
	return (data);
}

// void add_fd(t_token *tok)
// {
// if(tok->prev->type == REDIRECTION)
// {
// si infile
// on ajoute char
// }
// }

int error_msg(t_token *tok)
{
	if(tok->type == OPERATOR)
		printf("error\n");
	while(tok != NULL)
	{
		if(tok->close == false)
		{
			if(tok->type == PAR)
				write(2, UNCLOSED_PAR, sizeof(UNCLOSED_PAR));
			if(tok->type == SIMPLE_QUOTES || tok->type == DOUBLE_QUOTES)
				write(2, UNCLOSED_PAR, sizeof(UNCLOSED_PAR));
		}
		if(tok->next != NULL)
		{
			if(tok->type == REDIRECTION && (tok->next->type == REDIRECTION || tok->next->type == OPERATOR))
			{
				write(2 ,"syntax error near '", 19);
				write(2, tok->next->content, ft_strlen(tok->next->content));
				write(2, "'\n", 2);
			}
			if(tok->type == OPERATOR && tok->next->type == OPERATOR)
			{
				write(2 ,"syntax error near '", 19);
				write(2, tok->content, ft_strlen(tok->content));
				write(2, "'\n", 2);
			}
		}
		if(tok->next == NULL)
		{
			if(tok->type == REDIRECTION || tok->type == OPERATOR)
				printf("error\n");
		}
		if(tok->type == REDIRECTION)
		{
			if(strncmp(tok->content, ">>", 2) == 0)
				tok->type = APPEND;
			else if(strncmp(tok->content, "<<", 2) == 0)
				tok->type = HEREDOC;
			else if(tok->content[0] == '<' && tok->content[1] == '\0')
				tok->type = R_IN;
			else if(tok->content[0] == '>' && tok->content[1] == '\0')
				tok->type = R_OUT;
			else
				printf("error\n");
		}
		if(tok->type == OPERATOR)
		{

		}
		tok = tok->next;
	}
}

void	parsing(char *prompt)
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
		// printf("content: %s    ", tok->content);
		// printf("type: %d |  ", tok->type);
		// printf("state: %d\n", tok->state);
	}
	error_msg(tok->head);
		// add_fd(tok);
		// exec();
	free_tok(tok);
	// print_tok(tok->head);
}
