/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pattern_algo.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:44:58 by adrouin           #+#    #+#             */
/*   Updated: 2025/05/30 16:44:59 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "error.h"
#include "libft.h"
#include "minishell.h"
#include "tokenization.h"
#include "wildcards.h"
#include <dirent.h>
#include <errno.h>

bool	pattern_matching(char *str, char *file, t_wildcards *token)
{
	int	start;

	if (token->is_start == true)
	{
		start = ft_strlen(file) - ft_strlen(str);
		if (start < 0)
			return (false);
		if (ft_strncmp(str, &file[start], ft_strlen(str)) == 0)
			return (true);
	}
	if (token->is_middle == true)
	{
		if (ft_strnstr(file, str, ft_strlen(file)) != NULL)
			return (true);
	}
	if (token->is_end == true)
	{
		if (ft_strncmp(str, file, ft_strlen(str)) == 0)
			return (true);
	}
	return (false);
}

void	restore_array(char **array, char *delete)
{
	int	i;

	i = 0;
	while (array[i])
	{
		if (ft_strncmp(array[i], delete, (ft_strlen(delete) + 1)) == 0)
		{
			free(array[i]);
			break ;
		}
		i++;
	}
	while (array[i + 1])
	{
		array[i] = array[i + 1];
		i++;
	}
	array[i] = NULL;
}

void	pattern_recogniton(t_wildcards *head, t_wildcards *it)
{
	int		i;
	int		j;
	bool	match;

	i = 0;
	while (head->files[i])
	{
		match = false;
		j = 0;
		while (it->files[j])
		{
			if (ft_strncmp(head->files[i], it->files[j],
					(ft_strlen(head->files[i]) + 1)) == 0)
				match = true;
			j++;
		}
		if (match == false)
		{
			restore_array(head->files, head->files[i]);
			i--;
		}
		i++;
	}
}

bool	match_order(char *str, t_wildcards *it)
{
	int	i;
	int	limit;

	i = 0;
	limit = it->nb_token;
	while (i < limit)
	{
		str = ft_strnstr(str, (it + i)->str, ft_strlen(str));
		i++;
	}
	if (str == NULL)
		return (false);
	return (true);
}

void	sort_wildcards(t_wildcards *token)
{
	int	i;
	int	limit;

	i = 1;
	limit = token->nb_token;
	while (i < limit)
	{
		pattern_recogniton((token + 0), (token + i));
		i++;
	}
	i = 0;
	if (token->files != NULL)
	{
		while (token->files[i])
		{
			if (match_order(token->files[i], token) == false)
				restore_array(token->files, token->files[i]);
			else
				i++;
		}
	}
}
