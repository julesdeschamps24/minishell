#include "libft.h"
#include "minishell.h"
#include <stdio.h>
#include <stdlib.h>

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
		if (data->env[j][i] == '\'' || data->env[j][i] == '\"')
			env.i += add_quotes(&str, env.i, data->env[j][i]);
		else
			(*str)[env.i] = data->env[j][i];
		env.i++;
		i++;
	}
	(*str)[env.i] = '\0';
}

static int	is_var_splited(t_data *data, int var_loc, int name_size)
{
	int		i;
	char	*tmp;

	i = 0;
	tmp = ft_strdup(&data->env[var_loc][name_size]);
	if (tmp == NULL)
		return (1);
	while (tmp[i])
	{
		if (ft_isspace(tmp[i]))
		{
			free(tmp);
			return (2);
		}
		i++;
	}
	free(tmp);
	return (0);
}

int	ambious_redir_check(char *str, t_data *data)
{
	int	i;
	int	result;
	int	var_loc;

	i = 0;
	while (str[i])
	{
		if (str[i] == '$' && str[i + 1] != '?' && str[i + 1] != '\0')
		{
			var_loc = which_var(&str[i + 1], data, name_size(&str[i]));
			if (var_loc == -1)
				return (2);
			result = is_var_splited(data, var_loc, name_size(&str[i]));
			if (result == 1 || result == 2)
				return (result);
		}
		i++;
	}
	return (0);
}

char	*full_str_with_quotes(char *old_str, int size, t_data *data,
		t_state state)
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
