/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset_cmd.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:42:23 by adrouin           #+#    #+#             */
/*   Updated: 2025/05/30 16:42:25 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static	void	delete_str(t_data *data, int nb)
{
	free(data->env[nb]);
	while (data->env[nb])
	{
		data->env[nb] = data->env[nb + 1];
		nb++;
	}
}

static	int	is_args(char *arg, t_data *data)
{
	int	i;
	int	j;

	i = 0;
	if (data->is_env == true)
	{
		while (data->env[i])
		{
			j = 0;
			while (data->env[i][j] != '=')
				j++;
			if (ft_strncmp(data->env[i], arg, j) == 0)
				return (i);
			i++;
		}
	}
	return (-1);
}

void	unset_cmd(t_tds *tds, t_data *data)
{
	int	i;
	int	nb;

	i = 1;
	if (data->is_env == true)
	{
		while (tds->arg[i])
		{
			if (ft_strncmp("PATH", tds->arg[i], 5) == 0)
			{
				data->is_env = false;
				data->is_unset = true;
				break ;
			}
			nb = is_args(tds->arg[i], data);
			if (nb != -1)
				delete_str(data, nb);
			i++;
		}
	}
	tds->code_exit = 0;
}
