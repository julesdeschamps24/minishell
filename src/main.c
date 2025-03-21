/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <adrouin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/11 11:33:48 by adrouin           #+#    #+#             */
/*   Updated: 2025/03/21 15:28:54 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void print_list(t_list *head) {
    t_list *current = head;
    while (current != NULL) {
        printf("%s\n", current->str);
        current = current->next;
	}
}

int	main(int ac, char **av, char **env)
{
	t_data *data;
	(void)av;
	(void)ac;

	// data = malloc(sizeof(t_data));
	// if(!data)
		// return(0); //TODO /**Un bon retour d'erreur */ 
	prompt_display();

	
	//**Ça imprime les variables d'environnement qui sont dans data-env(une liste chainee)*/
	/**TO DO : relier chaque node a celui d'avant et extremité
	 * Fct pour add les export
	 * Fct de verification des doublons pour export
	 * Attention au cas unset env
	*/
	// init_env_list(data, env);
	// print_list(data->env);

	return (0);
}
