/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ll_tds.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: judescha <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/18 03:16:23 by judescha          #+#    #+#             */
/*   Updated: 2025/06/18 03:16:23 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "error.h"
#include "libft.h"
#include "minishell.h"
#include "tokenization.h"

t_tds	*new_tds(void)
{
	t_tds	*new;

	new = ft_calloc(sizeof(t_tds), 1);
	if (!new)
		return (NULL);
	new->fd_r = -2;
	new->fd_w = -2;
	new->fd_to_close = -2;
	new->last_fd = -2;
	new->first_pipe = true;
	return (new);
}

static t_token	*args_size(t_token *args, int *i, int *size)
{
	t_token	*end;

	while (args != NULL && args->priority >= 2)
	{
		if (args->priority == 3)
			(*size)++;
		if (args->prev == NULL)
			break ;
		if (args->prev->priority < 2)
			break ;
		args = args->prev;
	}
	end = args;
	while (args != NULL && args->priority >= 2)
	{
		(*i)++;
		if (args->next == NULL)
			break ;
		if (args->next->priority < 2)
			break ;
		args = args->next;
	}
	return (end);
}

static int	init_new_cmd(t_token *args, t_tds *new, int size)
{
	while (args->priority != 3)
		args = args->next;
	new->cat = IS_CMD;
	new->arg = malloc(sizeof(char *) * (size + 1));
	if (!new->arg)
		return (1);
	new->cmd = ft_strdup(args->content);
	if (!new->cmd)
		return (1);
	return (0);
}

static bool	need_break(t_token *arg)
{
	if (arg->next == NULL)
		return (true);
	if (arg->next->priority < 2)
		return (true);
	return (false);
}

t_token	*add_cmd(t_tds *new, t_token *args, int size, int k)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	args = args_size(args, &i, &size);
	if (init_new_cmd(args, new, size) == 1)
		return (NULL);
	while (j < i)
	{
		if (args->priority == 3)
		{
			new->arg[k] = ft_strdup(args->content);
			if (!new->arg[k])
				return (NULL);
			k++;
		}
		j++;
		if (need_break(args) == true)
			break ;
		args = args->next;
	}
	new->arg[k] = NULL;
	return (update_token(args, i));
}
