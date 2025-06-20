/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit_free.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <adrouin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:45:54 by adrouin           #+#    #+#             */
/*   Updated: 2025/06/20 15:00:46 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "free.h"
#include "libft.h"
#include "minishell.h"
#include "tokenization.h"
#include "wildcards.h"

void	free_data(t_data *data)
{
	if (data->old_pwd)
		free(data->old_pwd);
	if (data->pwd)
		free(data->pwd);
	if (data->built_in_name != NULL)
		free_s_array(data->built_in_name);
	if (data->is_unset == true)
	{
		free_s_array(data->env);
		data->env = NULL;
	}
	if (data->env != NULL)
		free_s_array(data->env);
	free(data);
}

int	error_msg(char *msg, void *ptr, int floor)
{
	if (msg != NULL)
		write(2, msg, ft_strlen(msg));
	if (floor == 1)
		free_data((t_data *)ptr);
	if (floor == 2)
		free((char *)ptr);
	if (floor == 3)
		free_token((t_token *)ptr);
	if (floor == 4)
		free_tds((t_tds *)ptr);
	if (floor == 5)
		free_wildcard((t_wildcards *)ptr);
	return (1);
}

void	exec_free(t_data *data)
{
	if (data->path)
		free(data->path);
	free(data->env);
	if (data->built_in_name)
		free(data->built_in_name);
	if (data->old_pwd)
		free(data->old_pwd);
	if (data->pwd)
		free(data->pwd);
}
