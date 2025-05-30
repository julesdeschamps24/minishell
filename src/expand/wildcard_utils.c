/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wildcard_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:45:48 by adrouin           #+#    #+#             */
/*   Updated: 2025/05/30 16:45:49 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "error.h"
#include "libft.h"
#include "minishell.h"
#include "tokenization.h"
#include "wildcards.h"

int	size_with_quotes(char *s)
{
	size_t	len;
	size_t	j;

	len = 0;
	j = 0;
	while (s[j])
	{
		if (s[j] == '\'' || s[j] == '"')
			len += 2;
		j++;
		len++;
	}
	return (len);
}

bool	wildcard_in(char *str)
{
	int		i;
	t_state	state;

	i = 0;
	state = NORMAL;
	while (str[i])
	{
		state = define_state(str[i], state);
		if (str[i] == '*' && state == NORMAL)
			return (true);
		i++;
	}
	return (false);
}

int	only_star(char *str)
{
	int		i;
	t_state	state;

	i = 0;
	state = NORMAL;
	while (str[i])
	{
		state = define_state(str[i], state);
		if (ft_strchr("\'\"*", str[i]) == NULL && state == NORMAL)
			break ;
		if (state == D_QUOTE_STATE && str[i + 1] != '"')
			break ;
		if (state == S_QUOTE_STATE && str[i + 1] != '\'')
			break ;
		i++;
	}
	if (str[i] != '\0')
		return (0);
	return (1);
}

int	token_counter(char *str)
{
	int	i;
	int	size;

	i = 0;
	size = only_star(str);
	if (size != 0)
		return (size);
	while (str[i])
	{
		if (str[i] != '*' && str[i] != '\0')
		{
			while (str[i] != '*' && str[i] != '\0')
				i++;
			size++;
		}
		else
		{
			while (str[i] == '*')
				i++;
		}
	}
	return (size);
}
