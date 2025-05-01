#include "minishell.h"
#include <stdio.h>
#include <stdlib.h>

// void free_tds(t_tds *tds)
// {
	// t_tds *head;
	// t_tds *left_root;
	// t_tds *right_root;
// 
	// head = tds;
	// right_root = tds;
	// left_root = tds;
	// if(tds->left_root)
		// free_tds(tds->left_root)

int convert_dollar_to_env(char **str, t_data *data)
{
	printf("%s\n", (*str));
	// si S_QUOTE on bloque l'expand
	//
	//TODO: 1 func memmemove pour supprimer les quotes, prend en arg str, type de quote, a voir avec les index
	//
	// lorsqu'on rencontre un S_QUOTE memmove pour supprimer les S_QUOTE + on avance a cet index
	// sinon 
	// si $ on fait l'expend
	// si 
	//
	// ou alors tripe aller retour
	// premier permet de calculer la taille necessaire pour le malloc
	// deuxime aller 2 etat
	// bool can_expand
	// quand elle rencontre un S_QUOTE can_expand == false jusqu'a rencontrer le prochain S_QUOTE
	// si can_expand == true, si str[i] == $ on expand 
	// deuxieme tour on envoie dans func avec memmove pour supprimer de tel quote jusqu'au prochain

	return (0);
}

int manage_env_expend(t_tds *head, t_data *data)
{
	if(head->left_root != NULL)
		manage_env_expend(head->left_root, data);
	if(head->right_root != NULL)
		manage_env_expend(head->right_root, data);
	if(head->cat != IS_OR && head->cat != IS_AND && head->cat != IS_PIPE)
	{
		if(head->cat != IS_CMD)
		{
			convert_dollar_to_env(&head->cmd, data);
		}
		else
		{
			int i;

			i = 0;
			while(head->arg[i])
			{
				convert_dollar_to_env(&head->arg[i], data);
				i++;
			}
		}
	}
	else
		printf("Not cmd\n");
	return (0);
}

int	prompt_display(t_data *data)
{
	char *prompt;

	while(1)
	{
		prompt = readline("[minishell] > ");
		if(!prompt || prompt == NULL)
		{
			if(prompt == NULL)
				printf("exit\n");
			break;
		}
		if(ft_strcmp(prompt, ""))
		{
			if(parsing(prompt, data) == 0)
			{
				if(manage_env_expend(data->tds, data) == 0)
					printf("succes\n");
					// tds_exec(data->tds, data);
			}
			// ft_wait_pid(data->tds, data);
			add_history(prompt);
		// if(data->tds != NULL)
			// free_tds(data->tds);
			free(prompt);
		}
	}
	return (0);
}
