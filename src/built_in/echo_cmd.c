/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo_cmd.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <adrouin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:40:52 by adrouin           #+#    #+#             */
/*   Updated: 2025/06/09 21:38:33 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static bool is_flag(char *arg)
{
	int j;
	
	j = 0;
	if(arg[j] == '-')
	{
		j++;
		while(arg[j] == 'n')
			j++;
		if((int)ft_strlen(arg) == j)
		return (true);
	}
	return (false);
}
static	int	count_flag(char **arg)
{
	int i;

	i = 1;
	while(arg[i] && is_flag(arg[i]) == true)
		i++;
	return(i-1);
}

static	void	write_with_flag(t_tds *tds)
{
	int nb_flag;

	nb_flag = count_flag(tds->arg) +1;
	if(!(tds->arg[nb_flag]))
		return;
	while(tds->arg[nb_flag])
	{
		printf("%s", tds->arg[nb_flag]);
		nb_flag++;
		if(tds->arg[nb_flag])
			printf(" ");
	}
}

void	echo_cmd(t_tds *tds)
{
	int	nb_arg;
	int i;

	if(!tds->arg[1])
		ft_printf("\n");
	else
	{
		if(is_flag(tds->arg[1]) == true)
			write_with_flag(tds);
		else
		{	i = 1;
			while(tds->arg[i])
			{
				write(1, tds->arg[i], ft_strlen(tds->arg[i]));
				//printf("%s", tds->arg[i]);
				i++;
				if(tds->arg[i])
					write(1, " ", 1);
			}
				write(1, "\n", 1);
		}
			
	}
	tds->code_exit = 0;
}
