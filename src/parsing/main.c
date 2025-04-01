/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Code <Code@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/11 11:33:48 by adrouin           #+#    #+#             */
/*   Updated: 2025/04/01 19:16:27 by Code             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"



int	main(int ac, char **av, char **env)
{
	t_data *data;
	(void)av;
	(void)ac;
	(void)env;

	data = malloc(sizeof(t_data));
	if(!data)
		return(0); //TODO /**Un bon retour d'erreur */ 
	prompt_display(data);
	return (0);
}
