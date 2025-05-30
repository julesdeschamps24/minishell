/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   split_wildcards_in_token.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:45:26 by adrouin           #+#    #+#             */
/*   Updated: 2025/05/30 16:45:26 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "error.h"
#include "libft.h"
#include "minishell.h"
#include "tokenization.h"
#include "wildcards.h"
#include <dirent.h>
#include <errno.h>

int	str_size(char *str, int i)
{
	int	size;

	size = 0;
	while (str[i] == '*')
		i++;
	while (str[i] && str[i] != '*')
	{
		i++;
		size++;
	}
	return (size);
}

void	wildcard_position(char *str, int j, t_wildcards *data, int i)
{
	int	start;

	start = j;
	while (str[j] == '*')
		j++;
	while (str[j] && str[j] != '*')
		j++;
	if (str[start] == '*' && str[j] == '*')
		(data + i)->is_middle = true;
	else if (str[start] == '*')
		(data + i)->is_start = true;
	else
		(data + i)->is_end = true;
}

char	*extract_token(char *str, int *j, t_wildcards *data_token, int k)
{
	int		size;
	char	*token;
	int		i;

	i = 0;
	size = str_size(str, (*j));
	wildcard_position(str, (*j), data_token, k);
	token = malloc(sizeof(char) * (size + 1));
	while (str[(*j)] == '*')
		(*j)++;
	while (str[(*j)] && str[(*j)] != '*')
	{
		token[i] = str[(*j)];
		(*j)++;
		i++;
	}
	token[i] = '\0';
	return (token);
}

int	cut_token(t_wildcards *token, char *str, int nb_token)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (i < nb_token)
	{
		(token + i)->str = extract_token(str, &j, token, i);
		if ((token + i)->str == NULL)
			return (1);
		(token + i)->nb_token = nb_token;
		i++;
	}
	return (0);
}
