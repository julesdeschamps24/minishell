/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_cmd.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <adrouin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:41:12 by adrouin           #+#    #+#             */
/*   Updated: 2025/06/17 11:31:20 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static	void	print_tab(char **env)
{
	int	i;

	i = 0;
	while (env[i])
	{
		write(1, env[i], ft_strlen(env[i]));
		write(1, "\n", 1);
		i++;
	}
}

void	env_cmd(t_tds *tds, t_data *data)
{
	if (data->is_env == false)
	{
		write(1, "No such file or directory\n", 27);
		tds->code_exit = 127;
	}
	else
	{
		print_tab(data->env);
		tds->code_exit = 0;
	}
}
