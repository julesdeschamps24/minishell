#include "expand.h"
#include "libft.h"
#include "minishell.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int	hd_expand_size(char *str, t_data *data)
{
	int	i;
	int	var_loc;
	int	name;

	i = 0;
	if (str[1] == '?')
		exit_code_size(data->exit_code);
	name = name_size(&str[i]);
	var_loc = which_var(&str[i + 1], data, name);
	if (var_loc == -1)
		return (0);
	return (ft_strlen(&data->env[var_loc][name]));
}

int	full_hd_size(char *str, t_data *data)
{
	int	i;
	int	size;

	i = 0;
	size = 0;
	while (str[i])
	{
		if (str[i] == '$' && ft_strchr("\'\" $", str[i + 1]) == NULL)
		{
			size += hd_expand_size(&str[i], data);
			i += (name_size(&str[i]) - 1);
		}
		else
			size++;
		i++;
	}
	return (size);
}

void var_fill(char *new, char *old, t_data *data)
{
	printf("%s\n", old);
}

void	fill_hd_var(char *new, char *old, t_data *data)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (old[i])
	{
		if (old[i] == '$' && ft_strchr("\'\" $", old[i + 1]) == NULL)
		{
			var_fill(&new[j], &old[i], data);
			j += hd_expand_size(&old[i], data);
			i += (name_size(&old[i]) - 1);
		}
		else
		{
			new[j] = old[i];
			j++;
		}
		i++;
	}
}

char	*expand_heredoc(char *str, t_data *data)
{
	int		size;
	char	*new;

	size = full_hd_size(str, data);
	new = malloc(sizeof(char) * (size + 1));
	if (!new)
		return (NULL);
	fill_hd_var(new, str, data);
	free(str);
	return (new);
}
