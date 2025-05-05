#include "minishell.h"
#include <stdio.h>
#include <stdlib.h>

static int name_size(char *str)
{
	int size;

	size = 1;
	while((size_t)ft_strchr("$ \'\"", str[size]) == 0)
		size++;
	return (size);
}

static int content_size(char *env_name, t_data *data, int name_size, t_state state)
{
	int i;
	int size;

	i = 0;
	if(((size_t)ft_strchr(" \'\"", env_name[0]) != 0 && state == D_QUOTE_STATE) || env_name[0] == '\0')
		return (1);
	while(data->env[i])
	{
		if(ft_strncmp(env_name, data->env[i], name_size) == 0 && data->env[i][name_size] == '=')
		{
			size = ft_strlen(&data->env[i][name_size + 1]);
			return (size);
		}
		i++;
	}
	return (0);
}

int size_full_str(char *str, t_data *data)
{
	int size;
	int name;
	int i;
	t_state state;

	size = 0;
	i = 0;
	state = NORMAL;
	while(str[i])
	{
		state = define_state(str[i], state);
		if(str[i] == '$' && state != S_QUOTE_STATE)
		{
			name = name_size(&str[i]);
			size += content_size(&str[(i + 1)], data, (name - 1), state);
			i += name;
		}
		else
		{
			i++;
			size++;
		}
	}
	return (size + 1);
}

int which_var(char *name, t_data *data, int name_size)
{
	int i;

	i = 0;
	while(data->env[i])
	{
		if(ft_strncmp(name, data->env[i], (name_size - 1)) == 0 && data->env[i][name_size - 1] == '=')
			return (i);
		i++;
	}
	return (-1);
}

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
