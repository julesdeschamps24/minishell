/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_cmd.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:41:12 by adrouin           #+#    #+#             */
/*   Updated: 2025/05/30 16:41:14 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static	void	print_tab(char **env)
{
	int	i;

	i = 0;
	while (env[i])
	{
		printf("%s\n", env[i]);
		i++;
	}
}

void	env_cmd(t_tds *tds, t_data *data)
{
	if (data->is_env == false)
	{
		printf("No such file or directory\n");
		tds->code_exit = 127;
	}
	else
	{
		print_tab(data->env);
		tds->code_exit = 0;
	}
}
