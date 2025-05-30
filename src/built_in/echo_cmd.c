/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo_cmd.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:40:52 by adrouin           #+#    #+#             */
/*   Updated: 2025/05/30 16:41:07 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static	void	write_str(char **arg)
{
	int	i;

	i = 0;
	while (arg[i])
	{
		printf("%s", arg[i]);
		if (arg[i +1])
			printf(" ");
		i++;
	}
}

static	void	write_flag_str(char **arg)
{
	int	i;

	i = 1;
	while (arg[i])
	{
		if (ft_strcmp(arg[i], "-n") != 0)
		{
			write_str(arg + i);
			break ;
		}
		i++;
	}
}

static	void	count_setup(char **arg, int *nb_flag, int *nb_arg)
{
	int	i;
	int	nb_arg_no_flag;

	nb_arg_no_flag = 0;
	(*nb_flag) = 0;
	i = 1;
	while (arg[i])
	{
		if (ft_strlen(arg[i]) == 2 && arg[i][0] == '-' && arg[i][1] == 'n')
		{
			if (nb_arg_no_flag == 0)
				(*nb_flag)++;
		}
		else
			nb_arg_no_flag += 1;
		i++;
	}
	(*nb_arg) = i;
}

void	echo_cmd(t_tds *tds)
{
	int	nb_flag;
	int	nb_arg;

	count_setup(tds->arg, &nb_flag, &nb_arg);
	if (nb_arg == 1)
		write(1, "\n", 1);
	else
	{
		if (nb_flag == 0)
		{
			write_str(tds->arg +1);
			printf("\n");
		}
		else
			write_flag_str(tds->arg);
	}
	tds->code_exit = 0;
}
