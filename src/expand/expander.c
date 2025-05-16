#include "expand.h"
#include "libft.h"
#include "minishell.h"
#include <stdio.h>
#include <stdlib.h>

// int exit_code(char *str, t_data *data, t_env_expand env)
// {
	// char *tmp;
// 
	// tmp = ft_itoa(data->exit_code);
	// int i;
// 
	// i = 0;
	// while(tmp[i])
	// {
		// str[env.i] = tmp[i];
		// env.i++;
		// i++;
	// }
	// return (i);
// }

void	add_var_content(char **str, t_env_expand env, t_data *data,
		t_state state)
{
	int	i;
	int	j;

	i = name_size(env.var);
	j = which_var(&env.var[1], data, i);
	// if(env.var[0] == '$' && env.var[1] == '?')
		// env.i = exit_code((*str), data, env);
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
		if (data->env[j][i] == '\'' || data->env[j][i] == '\"')
			env.i += add_quotes(&str, env.i, data->env[j][i], state);
		else
			(*str)[env.i] = data->env[j][i];
		env.i++;
		i++;
	}
	(*str)[env.i] = '\0';
}

char	*fill_str(char *old_str, int size, t_data *data, t_state state)
{
	int		i;
	int		j;
	char	*str;

	i = 0;
	j = 0;
	str = malloc(sizeof(char) * size);
	if (str == NULL)
		return (NULL);
	while (old_str[j])
	{
		state = define_state(old_str[j], state);
		if (old_str[j] == '$' && state != S_QUOTE_STATE && old_str[j
			+ 1] != '?')
		{
			add_var_content(&str, init_expand(&old_str[j], i), data, state);
			i += (content_size(&old_str[j + 1], data, (name_size(&old_str[j])
							- 1), state));
			j += (name_size(&old_str[j]));
		}
		else
			no_dollar_condition(str, old_str, &i, &j);
	}
	str[i] = '\0';
	return (str);
}
