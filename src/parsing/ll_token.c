/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ll_token.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:46:26 by adrouin           #+#    #+#             */
/*   Updated: 2025/05/30 16:46:27 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "error.h"
#include "free.h"
#include "minishell.h"
#include "tokenization.h"

t_token	*last_token(t_token *tok)
{
	t_token	*it;

	it = tok;
	while (it->next != NULL)
		it = it->next;
	return (it);
}

t_token	*first_token(t_token *tok)
{
	t_token	*it;

	it = tok;
	while (it->prev != NULL)
		it = it->prev;
	return (it);
}

static t_token	*new_token(char *content, t_tok_data data, t_token *head)
{
	t_token	*new;

	new = malloc(sizeof(t_token) * 1);
	if (!new)
		return (NULL);
	new->content = content;
	new->state = data.state;
	new->type = data.type;
	new->close = data.close;
	new->transformed = false;
	new->subtype = SB_NULL;
	new->priority = -1;
	new->next = NULL;
	new->prev = NULL;
	if (head == NULL)
		new->head = new;
	else
		new->head = head;
	return (new);
}

int	append_token(char *content, t_token **tok, t_tok_data data)
{
	t_token	*new;
	t_token	*it;

	if (*tok == NULL)
	{
		*tok = new_token(content, data, NULL);
		if (!(*tok))
			return (1);
	}
	else
	{
		it = last_token(*tok);
		new = new_token(content, data, (*tok)->head);
		if (!new)
			return (error_msg(NULL, it->head, 3));
		it->next = new;
		new->prev = it;
	}
	return (0);
}
