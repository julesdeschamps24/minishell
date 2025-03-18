#include "error.h"
#include "libft.h"
#include "minishell.h"
#include "tokenization.h"
#include <readline/chardefs.h>
#include <stdio.h>
#include <stdlib.h>

static int	define_type(char c)
{
	if (c == '|' || c == '&')
		return (OPERATOR);
	if (c == '<' || c == '>')
		return (REDIRECTION);
	if (c == '(' || c == ')')
		return (PARENTHESES);
	if(c == '\'')
		return SIMPLE_QUOTES;
	if(c == '"')
		return DOUBLE_QUOTES;
	if (c != '\0')
		return (WORD);
	else
		return (S_NULL);
}

static void define_tok(t_token *tok)
{
}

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

static void	append_token(char *content, t_token *tok)
{
	t_token	*new;
	t_token	*it;

	it = last_token(tok);
	new = new_token(content);
	it->next = new;
	new->prev = it;
}

static int extract_ope_redir(char *prompt, int i, int state)
{
	int size;

	size = 0;
		if (state == OPERATOR)
		{
			while (state == OPERATOR)
			{
				size++;
				i++;
				state = define_type(prompt[i]);
			}
		}
		else if (state == REDIRECTION)
		{
			while (state == REDIRECTION)
			{
				size++;
				i++;
				state = define_type(prompt[i]);
			}
		}
	return (size);
}

static int extract_par_word(char *prompt, int i, int state)
{
	int size;

	size = 0;
		if (state == PARENTHESES)
		{
			while (state == PARENTHESES)
			{
				size++;
				i++;
				state = define_type(prompt[i]);
			}
		}
		else if (state == WORD)
		{
			while (state == WORD)
			{
				size++;
				i++;
				state = define_type(prompt[i]);
			}
		}
		return (size);
}

// liste chaine faire une boucle while


static int copy_token(char *prompt, int i, int state, t_token *tok)
{
	int size;

	if(state == OPERATOR || state == REDIRECTION)
	{
		size = extract_ope_redir(prompt, i, state);
		i += size;
		append_token(ft_substr(prompt, (i - size), size), tok);
	}
	else if (state == PARENTHESES || state == WORD)
	{
		size = extract_par_word(prompt, i, state);
		i += size;
		append_token(ft_substr(prompt, (i - size), size), tok);
	}
	else
	{
		if(state == SIMPLE_QUOTES)
			append_token("'", tok);
		else if(state == DOUBLE_QUOTES)
			append_token("\"", tok);
		size = 1;
	}
	tok = last_token(tok);
	tok->type = state;
	define_tok(tok);
	return (size);
}

int	parsing(char *prompt)
{
	int	i;
	t_token *tok;
	int	state;

	i = 0;
	tok = new_token(prompt);
	while (prompt[i])
	{
		state = define_type(prompt[i]);
		i += copy_token(prompt, i, state, tok);
		tok = last_token(tok);
		printf("%s\n", tok->content);
	}
}
