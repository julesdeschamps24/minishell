#include "error.h"
#include "libft.h"
#include "minishell.h"
#include "tokenization.h"
#include <readline/chardefs.h>
#include <stdio.h>
#include <stdlib.h>

static int	define_state(char c)
{
	if (c == '|' || c == '&')
		return (OPERATOR);
	if (c == '<' || c == '>')
		return (REDIRECTION);
	if (c == '(' || c == ')')
		return (PARENTHESES);
	if (c != '\0')
		return (WORD);
	else
		return (S_NULL);
}

static void	parse_prompt(char *prompt, t_token *tok, int size)
{
	// on check char par char en fonction de l'operateur et l'etat
	// si '' ou "" token sera = a l'entierte de la string jusqu'a la prochaine quote
	// on fait une func qui renvoie un int pour savoir de combien doit avancer i
	ft_split_args(prompt);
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
	// gerer avec while tok != NULL free;
	new->content = content;
	new->state = S_NULL;
	new->type = T_NULL;
	new->next = NULL;
	return (new);
}

static void	append_token(char *content, t_token *tok)
{
	t_token	*new;
	t_token	*it;

	it = last_token(tok);
	new = new_token(content);
	it->next = new;
}

static char	*cut_token(char *str, int start, int end)
{
	int		i;
	char	*content;

	i = 0;
	content = malloc(sizeof(char) * ((end - start) + 1));
	while (start < end)
	{
		content[i] = str[start];
		start++;
		i++;
	}
	content[i] = '\0';
	printf("%s\n", content);
	return (content);
}

static int extract_ope_redir(char *prompt, int i, int state)
{
	int size;

	size = 0;
		if (state == OPERATOR)
		{
			while (state == OPERATOR)
			{
				state = define_state(prompt[i]);
				size++;
				i++;
			}
			cut_token(prompt, (i - size), (i - 1));
		}
		else if (state == REDIRECTION)
		{
			while (state == REDIRECTION)
			{
				state = define_state(prompt[i]);
				size++;
				i++;
			}
			cut_token(prompt, (i - size), (i - 1));
		}
	return (size - 1);
}

static int extract_par_word(char *prompt, int i, int state)
{
	int size;

	size = 0;
		if (state == PARENTHESES)
		{
			while (state == PARENTHESES)
			{
				state = define_state(prompt[i]);
				size++;
				i++;
			}
			cut_token(prompt, (i - size), (i - 1));
			i--;
		}
		else if (state == WORD)
		{
			while (state == WORD)
			{
				state = define_state(prompt[i]);
				size++;
				i++;
			}
			cut_token(prompt, (i - size), (i - 1));
			i--;
		}
		return (size - 1);
}

int	parsing(char *prompt)
{
	int	i;
	int	size;
	int	state;

	i = 0;
	while (prompt[i])
	{
		state = define_state(prompt[i]);
		if(state == OPERATOR || state == REDIRECTION)
			size = extract_ope_redir(prompt, i, state);
		else if (state == PARENTHESES || state == WORD)
			size = extract_par_word(prompt, i, state);
		else
			size = 1;
		i += size;
	}
}
