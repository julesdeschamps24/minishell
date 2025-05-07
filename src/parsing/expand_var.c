#include "minishell.h"
#include <stdio.h>
#include <stdlib.h>

int add_quotes(char ***str, int i, char quote_type)
{
	char add_quote;

	if(quote_type == '\"')
		add_quote = '\'';
	else
		add_quote = '\"';
	(**str)[i] = add_quote;
	(**str)[i + 1] = quote_type;
	(**str)[i + 2] = add_quote;
	return (2);
}

void	add_var_content(char **str, t_env_expand env, t_data *data,
		t_state state)
{
	int	i;
	int	j;

	i = name_size(env.var);
	j = which_var(&env.var[1], data, i);
	if (j < 0)
	{
		if ((state == D_QUOTE_STATE && (size_t)ft_strchr("\"$ ",
					env.var[1]) != 0) || (state == NORMAL
					&& env.var[1] == '\0'))
			(*str)[env.i] = '$';
		return ;
	}
	while (data->env[j][i])
	{
		if(data->env[j][i] == '\'' || data->env[j][i] == '\"')
			env.i += add_quotes(&str, env.i, data->env[j][i]);
		else
			(*str)[env.i] = data->env[j][i];
		env.i++;
		i++;
	}
	(*str)[env.i] = '\0';
}

char	*full_str_with_quotes(char *old_str, int size, t_data *data)
{
	int				i;
	int				j;
	char			*str;
	t_env_expand	env;
	t_state			state;

	i = 0;
	j = 0;
	state = NORMAL;
	str = malloc(sizeof(char) * size);
	if (str == NULL)
		return (NULL);
	while (old_str[j])
	{
		state = define_state(old_str[j], state);
		if (old_str[j] == '$' && state != S_QUOTE_STATE)
		{
			env.var = &old_str[j];
			env.i = i;
			add_var_content(&str, env, data, state);
			i += (content_size(&old_str[j + 1], data, (name_size(&old_str[j])
							- 1), state));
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

void	remove_quotes(char *str, t_state state, int i, int j)
{
	char	*read;

	read = str;
	while (read[i])
	{
		state = define_state(read[i], state);
		if ((read[i] != '\"' || state != D_QUOTE_STATE) && (read[i] != '\''
				|| state != S_QUOTE_STATE))
		{
			if ((read[i] != '\"' && read[i] != '\'' && state == NORMAL)
				|| state != NORMAL)
			{
				str[j] = read[i];
				j++;
			}
		}
		i++;
	}
	str[j] = '\0';
}

int	convert_dollar_to_env(char **str, t_data *data)
{
	int		size_need;
	char	*expand_str;

	size_need = size_full_str((*str), data);
	expand_str = full_str_with_quotes((*str), size_need, data);
	remove_quotes(expand_str, NORMAL, 0, 0);
	(*str) = expand_str;
	return (0);
}

int	manage_env_expend(t_tds *head, t_data *data)
{
	int	i;

	if (head->left_root != NULL)
		manage_env_expend(head->left_root, data);
	if (head->right_root != NULL)
		manage_env_expend(head->right_root, data);
	if (head->cat != IS_OR && head->cat != IS_AND && head->cat != IS_PIPE)
	{
		if (head->cat != IS_CMD && head->cat != IS_HEREDOC)
		{
			convert_dollar_to_env(&head->cmd, data);
		}
		else if(head->cat == IS_CMD)
		{
			i = 0;
			while (head->arg[i])
			{
				convert_dollar_to_env(&head->arg[i], data);
				i++;
			}
		}
		else
			remove_quotes(head->cmd, NORMAL, 0, 0);
	}
	else
		printf("Not cmd\n");
	return (0);
}
