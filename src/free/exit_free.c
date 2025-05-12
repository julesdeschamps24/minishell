#include "minishell.h"
#include "tokenization.h"
#include "wildcards.h"
#include "wildcards.h"
#include <stdlib.h>
#include <unistd.h>

void	free_data(t_data *data)
{
	int i;

	i = 0;
	if(data->built_in_name != NULL)
	{
		while(data->built_in_name[i] != NULL)
		{
			free(data->built_in_name[i]);
			i++;
		}
		free(data->built_in_name);
		i = 0;
	}
	if (data->env != NULL)
	{
		while (data->env[i] != NULL)
		{
			free(data->env[i]);
			i++;
		}
		free(data->env);
	}
	free(data);
}

int	err_msg(char *msg, void *ptr, int floor)
{
	if (msg != NULL)
		write(2, msg, ft_strlen(msg));
	if (floor == 1)
		free_data((t_data *)ptr);
	if(floor == 2)
		free((char *)ptr);
	if(floor == 3)
		free_token((t_token *)ptr);
	if(floor == 4)
		free_tds((t_tds *)ptr);
	if(floor == 5)
		free_wildcard((t_wildcards *)ptr);
	return (1);
}

void	free_array(char **array)
{
	int	i;

	i = 0;
	if(array)
	{
		while (array[i])
		{
			free(array[i]);
			i++;
		}
		free(array);
	}
}
// void free_tds(t_tds *tds)
// {
	// if(!tds)
		// return;
	// free_tds(tds->left_root);
	// free_tds(tds->right_root);
	// if(tds->cmd)
		// free(tds->cmd);
	// free_array(tds->arg);
	// if(tds->fd_rr)
		// free(tds->fd_rr);
	// if(tds->fd_ww)
		// free(tds->fd_ww);
	// free(tds);
// }

void exec_free(t_data *data)
{
	if(data->path)
		free(data->path);
	free(data->env);
	if(data->built_in_name)
		free(data->built_in_name);
	if(data->old_pwd)
		free(data->old_pwd);
	if(data->pwd)
		free(data->pwd);
	// if(data->tds)
		// free_tds(data->tds);	
}
// void	free_array(char **array)
// {
// 	int	i;

// 	i = 0;
// 	if(array)
// 	{
// 		while (array[i])
// 		{
// 			free(array[i]);
// 			i++;
// 		}
// 		free(array);
// 	}
// }
// void free_tds(t_tds *tds)
// {
// 	if(!tds)
// 		return;
// 	free_tds(tds->left_root);
// 	free_tds(tds->right_root);
// 	if(tds->cmd)
// 		free(tds->cmd);
// 	free_array(tds->arg);
// 	if(tds->fd_rr)
// 		free(tds->fd_rr);
// 	if(tds->fd_ww)
// 		free(tds->fd_ww);
// 	free(tds);
// }

// void exec_free(t_data *data)
// {
// 	if(data->path)
// 		free(data->path);
// 	free_array(data->env);
// 	if(data->built_in_name)
// 		free(data->built_in_name);
// 	if(data->old_pwd)
// 		free(data->old_pwd);
// 	if(data->pwd)
// 		free(data->pwd);
// 	if(data->tds)
// 		free_tds(data->tds);
// }
