#include "minishell.h"

//Choses a transmettre
//fd_r
// fd_w
// fd_ww
// fd_rr
// is_near_pipe
// is_in_infile
// is_in_outfile


// void manage_append(t_tds *tds, t_data *data)
// {
	// 
// }

static void update_redir_infile(t_tds *tds, t_data *data)
{
	int fd;
	char *file;

	tds->left_root->is_near_pipe = tds->is_near_pipe;
	if(tds->is_in_infile == false)
		tds->left_root->fd_rr = ft_strdup(tds->cmd); //PROTECT
	else
	{
		file = ft_strjoin(data->pwd, tds->cmd);
		fd = open(file, O_WRONLY | O_CREAT , S_IRUSR | S_IWUSR);
		if(fd == -1)
		{
			perror("open");
			return; //RETOUR ERREUR
		}
		close(fd);
		tds->left_root->fd_rr = ft_strdup(tds->fd_rr); //PROTECT
		tds->is_in_infile = true;
	}
	tds->left_root->is_in_infile = true;
	if (tds->fd_w == -2)
	{
		tds->left_root->fd_w = tds->fd_w;
		if(tds->fd_ww)
			tds->left_root->fd_ww = ft_strdup(tds->fd_ww);
	}
}

//<
void	manage_infile(t_tds *tds, t_data *data)
{	
	int pid;
	int status;

	update_redir_infile(tds, data);
	tds_exec(tds->left_root, data);
	if(tds->is_near_pipe == true)
		tds->code_exit = tds->left_root->code_exit;
	else
	{
		pid = waitpid(-1, &status, 0);
		WEXITSTATUS(status);
		tds->code_exit = status;
	}    
}

static void update_redir_outfile(t_tds *tds, t_data *data)
{
	char *file;
	int fd;
	tds->left_root->is_near_pipe = tds->is_near_pipe;
	if(tds->is_in_outfile == false)
		tds->left_root->fd_ww = ft_strdup(tds->cmd); //PROTECT
	else
	{
		file = ft_strjoin(data->pwd, tds->cmd);
		fd = open(file, O_WRONLY | O_CREAT , S_IRUSR | S_IWUSR);
		if(fd == -1)
		{
			perror("open");
			return; //RETOUR ERREUR
		}
		close(fd);
		tds->left_root->fd_ww = ft_strdup(tds->fd_ww); //PROTECT
		tds->is_in_outfile = true;
	}
	tds->left_root->is_in_outfile = true;
	if (tds->fd_w == -2)
	{
		tds->left_root->fd_r = tds->fd_r;
		if(tds->fd_rr)
			tds->left_root->fd_rr = ft_strdup(tds->fd_rr);
	}
}
//>
void	manage_outfile(t_tds *tds, t_data *data)
{
	int pid;
	int status;

	update_redir_outfile(tds, data);
	tds_exec(tds->left_root, data);
	if(tds->is_near_pipe == true)
		tds->code_exit = tds->left_root->code_exit;
	else
	{
		pid = waitpid(-1, &status, 0);
		WEXITSTATUS(status);
		tds->code_exit = status;
	}
}
