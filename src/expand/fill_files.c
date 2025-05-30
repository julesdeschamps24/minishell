/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fill_files.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:44:42 by adrouin           #+#    #+#             */
/*   Updated: 2025/05/30 16:44:43 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "error.h"
#include "libft.h"
#include "minishell.h"
#include "tokenization.h"
#include "wildcards.h"
#include <dirent.h>
#include <errno.h>

static int	protect_quotes(char *str, int i, char quote_type)
{
	char	add_quote;

	if (quote_type == '\"')
		add_quote = '\'';
	else
		add_quote = '\"';
	str[i] = add_quote;
	str[i + 1] = quote_type;
	str[i + 2] = add_quote;
	return (2);
}

static char	*ft_strdup_for_quotes(const char *s)
{
	size_t	len;
	size_t	i;
	size_t	j;
	char	*str;

	len = size_with_quotes((char *)s);
	str = (char *)malloc(sizeof(char) * (len + 1));
	if (!str)
		return (NULL);
	i = 0;
	j = 0;
	while (i < len)
	{
		if (s[j] != '\'' && s[j] != '"')
			str[i] = s[j];
		else
			i += protect_quotes(str, i, s[j]);
		i++;
		j++;
	}
	str[i] = '\0';
	return (str);
}

static int	size_need_for_files(t_wildcards *token, char *str)
{
	int				size;
	DIR				*dir;
	struct dirent	*entry;

	size = 0;
	dir = opendir("./");
	if (dir == NULL)
		return (1);
	entry = readdir(dir);
	while (entry != NULL)
	{
		if (entry->d_name[0] != '.' && (pattern_matching(str, entry->d_name,
					token) == true))
			size++;
		entry = readdir(dir);
	}
	closedir(dir);
	return (size);
}

static int	fill_files(t_wildcards *token, char *str)
{
	int				i;
	DIR				*dir;
	struct dirent	*entry;

	i = 0;
	dir = opendir("./");
	if (dir == NULL)
		return (1);
	entry = readdir(dir);
	while (entry != NULL)
	{
		if (entry->d_name[0] != '.' && (pattern_matching(str, entry->d_name,
					token) == true))
		{
			token->files[i] = ft_strdup_for_quotes(entry->d_name);
			if (token->files[i] == NULL)
				return (1);
			i++;
		}
		entry = readdir(dir);
	}
	token->files[i] = NULL;
	closedir(dir);
	return (0);
}

int	add_files(t_wildcards *token)
{
	int	i;
	int	size;
	int	limit;

	i = 0;
	limit = token->nb_token;
	while (i < limit)
	{
		size = size_need_for_files((token + i), (token + i)->str);
		(token + i)->files = malloc(sizeof(char *) * (size + 1));
		if ((token + i)->files == NULL)
			return (1);
		if (fill_files((token + i), (token + i)->str) == 1)
			return (1);
		i++;
	}
	return (0);
}
