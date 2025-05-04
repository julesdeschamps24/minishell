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
	if((size_t)ft_strchr(" \'\"", env_name[0]) != 0 && state == D_QUOTE_STATE)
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

// void add_var_content(char **str, char *env_str, t_data *data, int *k, int size)
// {
	// int env;
	// int j;
// 
	// j = 0;
	// env = 1;
	// while(ft_strchr("$ \"\'", env_str[env]))
		// env++;
	// while(data->env[j])
	// {
		// if(ft_strncmp(&env_str[1], data->env[j], (env - 1)) == 0 && data->env[j][env - 1] == '=')
		// {
			// (*str)[(*k)] = '\0';
			// (*k) += ft_strlcat(&(*str)[(*k)], &data->env[j][env], size);
			// printf("%s\n", (*str));
			// break;
		// }
		// j++;
	// }
// }

void add_var_content(char **str, char *env, t_data *data, int i)
{
	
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
	printf("%d\n", size);
	return (size + 1);
}

char *full_str_with_quotes(char *old_str, int size, t_data *data)
{
	int i;
	int j;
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
			add_var_content(&str, &old_str[j], data, size);
		else
		{
			str[i] = old_str[j];
			i++;
			j++;
		}
	}
	return (str);
}

// soit dans premier fonction je renvoie une struct avec taille 


typedef struct s_env_expand
{
	char **vars;
	int nb_vars;
	int full_size;
}		t_env_expand;

int convert_dollar_to_env(char **str, t_data *data)
{

	int size_need;
	// char *expand_str;
// 
	size_need = size_full_str((*str), data);
	// expand_str = full_str_with_quotes((*str), size_need, data);
	// printf("%s\n", expand_str);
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
