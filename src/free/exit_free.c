#include "minishell.h"
#include "tokenization.h"
#include <stdlib.h>
#include <unistd.h>

void	free_data(t_data *data, int floor)
{
	int	i;

	i = 0;
	if(floor >= 3)
	{
		while(data->built_in_name[i]  != NULL)
		{
			free(data->built_in_name[i]);
			i++;
		}
		free(data->built_in_name);
		i = 0;
	}
	if (floor >= 2)
	{
		while (data->env[i] != NULL)
		{
			free(data->env[i]);
			i++;
		}
		free(data->env);
	}
	if (floor >= 1)
		free(data);
}

int	err_msg(char *msg, void *ptr, int floor, int under_floor)
{
	if (msg != NULL)
		write(2, msg, ft_strlen(msg));
	if (floor == 1)
		free_data((t_data *)ptr, under_floor);
	if(floor == 2)
		free((char *)ptr);
	if(floor == 3)
		free_token((t_token *)ptr);
	return (1);
}
