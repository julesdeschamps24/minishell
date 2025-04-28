#include "minishell.h"
#include "tokenization.h"
#include <stdlib.h>
#include <unistd.h>

//exemple

static void free_state(t_token *ptr, int under_floor)
{
	// if(under_floor > 0)
		free_tok(ptr);
}

//floor correspond a la structure a free
//under_floor correspond au differentes variables a free a l'interieure d'un structure (d'un floor)
void exit_msg(char *msg, void *ptr, int floor, int under_floor)
{
	t_token *tok;

	write(2, msg, ft_strlen(msg));
	if(floor > 0 && under_floor > 0)
	{
		tok = ptr;
		free_state(tok, under_floor);
	}
	exit(1);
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
void free_tds(t_tds *tds)
{
	if(!tds)
		return;
	free_tds(tds->left_root);
	free_tds(tds->right_root);
	if(tds->cmd)
		free(tds->cmd);
	free_array(tds->arg);
	if(tds->fd_rr)
		free(tds->fd_rr);
	if(tds->fd_ww)
		free(tds->fd_ww);
	free(tds);
}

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
	if(data->tds)
		free_tds(data->tds);	
}
