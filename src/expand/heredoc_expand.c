/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_expand.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:44:50 by adrouin           #+#    #+#             */
/*   Updated: 2025/05/30 16:44:50 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "expand.h"
#include "libft.h"
#include "minishell.h"

int	hd_expand_size(char *str, t_data *data)
{
	int	i;
	int	var_loc;
	int	name;

	i = 0;
	if (str[1] == '?')
		return (exit_code_size(data->exit_code));
	name = name_size(&str[i]);
	var_loc = which_var(&str[i + 1], data, name);
	if (var_loc == -1)
		return (0);
	return (ft_strlen(&data->env[var_loc][name]));
}

int	full_hd_size(char *str, t_data *data)
{
	int	i;
	int	size;

	i = 0;
	size = 0;
	while (str[i])
	{
		if (str[i] == '$' && ft_strchr("\'\" $", str[i + 1]) == NULL)
		{
			size += hd_expand_size(&str[i], data);
			i += (name_size(&str[i]) - 1);
		}
		else
			size++;
		i++;
	}
	return (size);
}

void	var_fill(char *new, char *old, t_data *data)
{
	int	i;
	int	var_loc;
	int	name;

	i = 0;
	if (old[1] == '?')
	{
		add_exit_code(new, i, data->exit_code);
		return ;
	}
	name = name_size(&old[0]);
	var_loc = which_var(&old[1], data, name);
	if (var_loc == -1)
		return ;
	while (data->env[var_loc][name])
	{
		new[i] = data->env[var_loc][name];
		i++;
		name++;
	}
}

void	fill_hd_var(char *new, char *old, t_data *data)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (old[i])
	{
		if (old[i] == '$' && ft_strchr("\'\" $", old[i + 1]) == NULL)
		{
			var_fill(&new[j], &old[i], data);
			j += hd_expand_size(&old[i], data);
			i += (name_size(&old[i]) - 1);
		}
		else
		{
			new[j] = old[i];
			j++;
		}
		i++;
	}
}

char	*expand_heredoc(char *str, t_data *data, bool *valid, int *n)
{
	int		size;
	char	*new;

	size = full_hd_size(str, data);
	(*n) = size;
	new = malloc(sizeof(char) * (size + 1));
	if (!new)
	{
		(*valid) = false;
		return (NULL);
	}
	fill_hd_var(new, str, data);
	free(str);
	return (new);
}
