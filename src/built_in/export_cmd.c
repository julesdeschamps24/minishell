/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_cmd.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <adrouin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:42:04 by adrouin           #+#    #+#             */
/*   Updated: 2025/05/30 18:26:45 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

bool	check_str(char *str, int *nb_equal)
{
	int	i;

	i = 0;
	if ((str[i] < 'a'
			|| str[i] > 'z') && (str[i] < 'A' || str[i] > 'Z') && str[i] != '_')
		return (false);
	i++;
	while (str[i])
	{
		if (str[i] == '+')
		{
			if (!str[i + 1] || str[i + 1] != '=')
				return (false);
			i++;
		}
		if (str[i] == '=')
		{
			while (str[i] == '=')
			{
				(*nb_equal)++;
				i++;
			}
			return (true);
		}
		if ((str[i] < 'a' || str[i] > 'z') && (str[i] < 'A'
				|| str[i] > 'Z') && str[i] != '_' && (str[i] < '0'
				|| str[i] > '9'))
			return (false);
		i++;
	}
	return (true);
}

bool	is_already_in_comp(char *str, char *env, int i, int count_p)
{
	if (count_p != 0)
	{
		if (ft_strncmp(str, env, i - 1) == 0)
			return (true);
	}
	else
	{
		if (ft_strncmp(str, env, i) == 0 && env[i] == '=')
			return (true);
	}
	return (false);
}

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

bool	do_export(char *str, t_data *data)
{
	int	nb_equal;

	nb_equal = 0;
	if (!check_str(str, &nb_equal))
	{
		ft_printf_err("export: \'%s\': not a valid identifier\n", str);
		return (false);
	}
	if (str && data->is_env == true && nb_equal != 0)
	{
		if (!is_already_in(data->env, str))
		{
			if (insert_str(data, str) == false)
				return (false);
		}
		else
		{
			if (replace_str(data, str) == false)
				return (false);
		}
	}
	return (true);
}

bool	export_cmd(t_tds *tds, t_data *data)
{
	int	i;

	i = 1;
	while (tds->arg[i])
	{
		if (data->is_env == false && ft_strncmp(data->path,
				tds->arg[i], ft_strlen(data->path)) == 0)
		{
			data->env = data->safe_env;
			data->is_env = true;
			i++;
			continue ;
		}
		if (do_export(tds->arg[i], data) == false)
		{
			tds->code_exit = 1;
			return (false);
		}
		i++;
	}
	tds->code_exit = 0;
	return (true);
}
