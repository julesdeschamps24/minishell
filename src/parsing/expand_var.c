#include "minishell.h"
#include <stdio.h>
#include <stdlib.h>


void add_var_content(char **str, t_env_expand env, t_data *data, t_state state)
{
	int i;
	int j;

	i = name_size(env.var);
	j = which_var(&env.var[1], data, i);
	if(j < 0)
	{
		if((state == D_QUOTE_STATE && (size_t)ft_strchr("\"$ ", env.var[1]) != 0) || (state == NORMAL && env.var[1] == '\0'))
			(*str)[env.i] = '$';
		return;
	}
	while(data->env[j][i])
	{
		(*str)[env.i] = data->env[j][i];
		env.i++;
		i++;
	}
	(*str)[env.i] = '\0';
}

char *full_str_with_quotes(char *old_str, int size, t_data *data)
{
	int i;
	int j;
	char *str;
	t_env_expand env;
	t_state state;

	i = 0;
	j = 0;
	state = NORMAL;
	str = malloc(sizeof(char) * size);
	if(str == NULL)
		return (NULL);
	while(old_str[j])
	{
		state = define_state(old_str[j], state);
		if(old_str[j] == '$' && state != S_QUOTE_STATE)
		{
			env.var = &old_str[j];
			env.i = i;
			add_var_content(&str, env, data, state);
			i += (content_size(&old_str[j + 1], data, (name_size(&old_str[j]) - 1), state));
			j += (name_size(&old_str[j]));
		}
		else
		{
			str[i] = old_str[j];
			i++;
			j++;
		}
	}
	str[i] = '\0';
	return (str);
}

int convert_dollar_to_env(char **str, t_data *data)
{
	int size_need;
	char *expand_str;
// 
	size_need = size_full_str((*str), data);
	expand_str = full_str_with_quotes((*str), size_need, data);
	// printf("%d\n", size_need);
	printf("final: %s\n", expand_str);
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
