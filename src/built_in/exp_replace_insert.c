/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exp_replace_insert.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <adrouin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:41:53 by adrouin           #+#    #+#             */
/*   Updated: 2025/06/23 15:23:13 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

bool	is_already_in(char **env, char *str)
{
	int	i;
	int	j;
	int	count_p;

	j = 0;
	i = 0;
	count_p = 0;
	while (str[i] != '=')
	{
		if (str[i] == '+')
			count_p++;
		i++;
	}
	while (env[j])
	{
		if (is_already_in_comp(str, env[j], i, count_p) == true)
			return (true);
		j++;
	}
	return (false);
}

bool	replace_str(t_data *data, char *str)
{
	int	i;
	int	j;
	int	count_p;
	int	res;

	count_p = 0;
	j = 0;
	i = 0;
	while (str[i] != '=')
	{
		if (str[i] == '+')
			count_p++;
		i++;
	}
	while (data->env[j])
	{
		if (count_p != 0)
			res = do_replace_p(data, str, j, i);
		else
			res = do_replace_np(data, str, j, i);
		if (res == false || res == true)
			return (res);
		j++;
	}
	return (true);
}

int do_replace_p(t_data *data, char *str, int j, int i)
{
	char	*temp;
	int		len;

	if (ft_strncmp(str, data->env[j], i -1) == 0)
		{
			len = ft_strlen(str + i + 0) + ft_strlen(data->env[j]) + 1;
			temp = malloc(sizeof(char) * len);
			if (temp == NULL)
				return (false);
			ft_strlcpy(temp, data->env[j], ft_strlen(data->env[j]) + 1);
			ft_strcat(temp, str + i + 1);
			free(data->env[j]);
			data->env[j] = temp;
			return (true);
		}
	return(-1);
}

int do_replace_np(t_data *data, char *str, int j, int i)
{
	if (!ft_strncmp(str, data->env[j], i) && data->env[j][i] == '=')
	{
		free(data->env[j]);
		data->env[j] = ft_strdup(str);
		if (data->env[j] == NULL)
			return (false);
		return (true);
	}
	return (-1);
}

bool	insert_str(t_data *data, char *str)
{
	int		i;
	char	**temp;

	i = 0;
	while (data->env[i])
		i++;
	temp = ft_calloc(sizeof(char *), i + 2);
	if (!temp)
		return (false);
	i = 0;
	while (data->env[i])
	{
		temp[i] = ft_strdup(data->env[i]);
		if (temp[i] == NULL)
			return (false);
		i++;
	}
	temp[i] = ft_strdup(str);
	if (temp[i] == NULL)
		return (false);
	free_s_array(data->env);
	data->env = temp;
	data->safe_env = data->env;
	path_pointer(data);
	return (true);
}
