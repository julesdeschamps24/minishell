#include "error.h"
#include "libft.h"
#include "minishell.h"
#include "tokenization.h"
#include <readline/chardefs.h>
#include <stdio.h>
#include <stdlib.h>

//
// static void define_tok(t_token *tok)
// {
// if(tok->state == NORMAL)
// {
// if(tok->type == DOUBLE_QUOTES)
// tok->state = DOUBLE_QUOTE;
// if(tok->type == SIMPLE_QUOTES)
// tok->state = SIMPLE_QUOTE;
// if(tok->type == PAR)
// tok->state = PARENTHESES;
// }
// if(tok->state == DOUBLE_QUOTE && tok->type == DOUBLE_QUOTE)
// tok->state = NORMAL;
// }
//
//
//
// static int extract_ope_redir(char *prompt, int i, int state)
// {
// int size;
//
// size = 0;
// if (state == OPERATOR)
// {
// while (state == OPERATOR)
// {
// size++;
// i++;
// state = define_type(prompt[i]);
// }
// }
// else if (state == REDIRECTION)
// {
// while (state == REDIRECTION)
// {
// size++;
// i++;
// state = define_type(prompt[i]);
// }
// }
// return (size);
// }
//
// static int extract_par_word(char *prompt, int i, int state)
// {
// int size;
//
// size = 0;
// if (state == PARENTHESES)
// {
// while (state == PARENTHESES)
// {
// size++;
// i++;
// state = define_type(prompt[i]);
// }
// }
// else if (state == WORD)
// {
// while (state == WORD)
// {
// size++;
// i++;
// state = define_type(prompt[i]);
// }
// }
// return (size);
// }
//
// static int extract_quotes(char *prompt, int i, int state)
// {
// int size;
//
// size = 0;
// if (state == DOUBLE_QUOTE)
// {
// i++;
// while (state != PARENTHESES)
// {
// size++;
// i++;
// state = define_type(prompt[i]);
// }
// }
// else if (state == WORD)
// {
// while (state == WORD)
// {
// size++;
// i++;
// state = define_type(prompt[i]);
// }
// }
// return (size);
// }
//
//
//
//
// static int copy_token(char *prompt, int i, int type, t_token *tok)
// {
// int size;
//
// tok = last_token(tok);
// if(tok->state == NORMAL || tok->state == S_NULL)
// {
// if(type == T_NULL || type == DOUBLE_QUOTES || type == SIMPLE_QUOTES)
// {
// if(type == SIMPLE_QUOTES)
// append_token("'", tok);
// else if(type == DOUBLE_QUOTES)
// append_token("\"", tok);
// size = 1;
// }
// else
// {
// if(type == OPERATOR || type == REDIRECTION)
// size = extract_ope_redir(prompt, i, type);
// else
// size = extract_par_word(prompt, i, type);
// i += size;
// append_token(ft_substr(prompt, (i - size), size), tok);
// }
// }
// else
// {
// size = extract_quotes(prompt, i, type);
// i += size;
// append_token(ft_substr(prompt, (i - size), size), tok);
// }
// tok = last_token(tok);
// tok->type = type;
// define_tok(tok);
// return (size);
// }

static t_token	*last_token(t_token *tok)
{
	t_token	*it;

	it = tok;
	while (it->next != NULL)
		it = it->next;
	return (it);
}

static t_token	*new_token(char *content)
{
	t_token	*new;

	new = malloc(sizeof(t_token) * 1);
	if (!new)
		exit_msg(MEM_ALLOC_MSG, new, 0, 0);
	new->content = content;
	new->state = S_NULL;
	new->type = T_NULL;
	new->next = NULL;
	new->prev = NULL;
	return (new);
}

static void	append_token(char *content, t_token **tok)
{
	t_token	*new;
	t_token	*it;

	if (*tok == NULL)
		*tok = new_token(content);
	else
	{
		it = last_token(*tok);
		new = new_token(content);
		it->next = new;
		new->prev = it;
	}
}

static int	define_type(char c)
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
		return (S_NULL);
}

static int	define_state(char c, int state)
{
	if (state == NORMAL)
	{
		if (c == '"')
			return (DOUBLE_QUOTE);
		if (c == '\'')
			return (SIMPLE_QUOTE);
		if (c == '(')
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

// static char *extract_token(char *str, int *i)
// {
// int first_char_type;
// int size;
// int type;
// int state;
// char *ret;
//
// size = 0;
// first_char_type = define_type(str[*i]);
// state = define_state(str[*i], 1);
// if(first_char_type == PAR)
// ret = manage_par(str, &i);
// while(str[*i])
// {
// (*i)++;
// size++;
// type = define_type(str[*i]);
// if(type != first_char_type && state == NORMAL)
// break ;
// if(type == first_char_type && state != NORMAL)
// {
// (*i)++;
// size++;
// break ;
// }
// state = define_state(str[*i], state);
// }
// ret = ft_substr(str, ((*i) - size), size);
// if(!ret)
// return (NULL);
// return (ret);
// }

static t_tok_data	manage_par(char *str, int **i, t_tok_data data)
{
	int first;
	int last;

	first = 0;
	last = 0;
	data.type = PAR;
	while(str[**i])
	{
		if(str[**i] == '(')
			first++;
		if(str[**i] == ')')
			last++;
		data.len++;
		++(**i);
		if(last >= first)
			break;
	}
	return (data);
}

static t_tok_data	token_data(char *str, int *i)
{
	t_tok_data	data;
	t_type		first_char_type;

	data.len = 0;
	data.start = (*i);
	first_char_type = define_type(str[*i]);
	data.state = define_state(str[*i], 1);
	if (data.state == PARENTHESES)
		data = manage_par(str, &i, data);
	while (str[*i] && data.type != PAR)
	{
		(*i)++;
		data.len++;
		data.type = define_type(str[*i]);
		if (data.type != first_char_type && data.state == NORMAL)
			break ;
		if (data.type == first_char_type && data.state != NORMAL)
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
		data = token_data(prompt, &i);
		str = ft_substr(prompt, data.start, data.len);
		// str = extract_token(prompt, &i);
		// append_token(args[i], &tok);
		// type = define_type(prompt[i]);
		// i += copy_token(prompt, i, type, tok);
		// tok = last_token(tok);
		printf("content: %s \n", str);
		// printf("type: %d |  ", tok->type);
		// printf("state: %d\n", tok->state);
	}
}
