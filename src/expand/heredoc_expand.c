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
		if (str[i] == '$')
		{
			size += hd_expand_size(&str[i], data);
			i += (name_size(str) - 1);
		}
		else
			size++;
		i++;
	}
	return (size);
}

char	*expand_heredoc(char *str, t_data *data)
{
	int		size;
	char	*new;

	size = full_hd_size(str, data);
	new = malloc(sizeof(char) * (size + 1));
	if (!new)
		return (NULL);
	free(str);
	return (new);
}
