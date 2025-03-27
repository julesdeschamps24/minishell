/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <adrouin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/11 11:33:48 by adrouin           #+#    #+#             */
/*   Updated: 2025/03/26 18:23:59 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"



int	main(int ac, char **av, char **env)
{
	t_data *data;
	(void)av;
	(void)ac;

	data = malloc(sizeof(t_data));
	if(!data)
		return(0); //TODO /**Un bon retour d'erreur */ 
	prompt_display();
	return (0);
}
