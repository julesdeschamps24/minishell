/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   restore_tds_wildcards.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:45:12 by adrouin           #+#    #+#             */
/*   Updated: 2025/05/30 16:45:12 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "error.h"
#include "libft.h"
#include "minishell.h"
#include "tokenization.h"
#include "wildcards.h"
#include <stddef.h>

int	fill_redirection(t_wildcards *token, t_tds *tds)
{
	if (ft_strvlen(token->files) == 1)
	{
		free(tds->cmd);
		tds->cmd = ft_strdup(token->files[0]);
		if (tds->cmd == NULL)
			return (-1);
	}
	else if (ft_strvlen(token->files) > 1)
	{
		tds->is_ambigous = true;
		tds->code_exit = 1;
	}
	return (0);
}

char	**fill_before_wildcard(t_wildcards *token, t_tds *tds, char *str,
		int *i)
{
	char	**arr;
	int		size;

	size = (ft_strvlen(token->files) + ft_strvlen(tds->arg));
	arr = malloc(sizeof(char *) * (size + 1));
	if (!arr)
		return (NULL);
	while (ft_strncmp(str, tds->arg[(*i)], (ft_strlen(str) + 1)))
	{
		arr[(*i)] = ft_strdup(tds->arg[(*i)]);
		if (!arr[(*i)])
		{
			free_s_array(arr);
			return (NULL);
		}
		(*i)++;
	}
	return (arr);
}

int	fill_wildcards(t_wildcards *token, char **arr, char *str, int *k)
{
	int	j;

	j = 0;
	while (token->files[j])
	{
		arr[(*k)] = ft_strdup(token->files[j]);
		if (!arr[(*k)])
			return (-1);
		(*k)++;
		j++;
	}
	if (j == 0)
	{
		j++;
		arr[(*k)] = ft_strdup(str);
		if (!arr[(*k)])
			return (-1);
		(*k)++;
	}
	return (j);
}

int	fill_after_wildcards(t_tds *tds, char **arr, int *k, int *i)
{
	while (tds->arg[(*i)])
	{
		arr[(*k)] = ft_strdup(tds->arg[(*i)]);
		if (!arr[(*k)])
		{
			free_s_array(arr);
			return (-1);
		}
		(*i)++;
		(*k)++;
	}
	arr[(*k)] = NULL;
	free_s_array(tds->arg);
	tds->arg = arr;
	return (0);
}

int	update_tds_arg(t_wildcards *token, t_tds *tds, char *str)
{
	char	**arr;
	int		i;
	int		j;
	int		k;

	i = 0;
	j = 0;
	arr = fill_before_wildcard(token, tds, str, &i);
	if (!arr)
		return (-1);
	k = i;
	if (token->files)
	{
		j = fill_wildcards(token, arr, str, &k);
		if (j == -1)
		{
			free_s_array(arr);
			return (-1);
		}
	}
	i++;
	if (fill_after_wildcards(tds, arr, &k, &i) == -1)
		return (-1);
	return (j);
}
