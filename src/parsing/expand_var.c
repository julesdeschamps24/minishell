#include "minishell.h"
#include <stdio.h>
#include <stdlib.h>

int var_size(char *str, t_data *data, int *index)
{
	int size;
	int i;
	int j;

	j = 0;
	i = 1;
	size = 0;
	while(str[i] != '$' && str[i] != ' ' && str[i] != '"' && str[i] != '\0')
	{
		(*index)++;
		i++;
	}
	while(data->env[j])
	{
		if(ft_strncmp(&str[1], data->env[j], (i - 1)) == 0 && data->env[j][i - 1] == '=')
		{
			size = ft_strlen(&data->env[j][i]);
			break;
		}
		j++;
	}
	return (size);
}

int size_full_str(char *str, t_data *data)
{
	int size;
	int i;
	int tmp;
	t_state state;

	size = 0;
	i = 0;
	state = NORMAL;
	while(str[i])
	{
		state = define_state(str[i], state);
		if(str[i] == '$' && state != S_QUOTE_STATE)
		{
			tmp = var_size(&str[i], data, &i);
			size += (tmp - 1);
		}
		i++;
		size++;
	}
	return (size + 1);
}

void change_var(char **str, char *env, int start)
{
	printf("a: %s\n", (env));
}

char *full_str_with_quotes(char *old_str, int size, t_data *data)
{
	int i;
	int j;
	int v_size;
	char *str;
	t_state state;

	i = 0;
	j = 0;
	state = NORMAL;
	str = malloc(sizeof(char) * size);
	if(str == NULL)
		return (NULL);
	while(i < (size + 1))
	{
		state = define_state(str[i], state);
		if(old_str[j] == '$' && state != S_QUOTE_STATE)
		{
			v_size = var_size(&old_str[j], data, &j);
			change_var(&str, &old_str[j], i);
		}
		str[i] = old_str[j];
		i++;
		j++;
	}
	return (str);
}

int convert_dollar_to_env(char **str, t_data *data)
{
	int size_need;
	char *expand_str;

	size_need = size_full_str((*str), data);
	expand_str = full_str_with_quotes((*str), size_need, data);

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
