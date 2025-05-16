#include "minishell.h"


static bool forward_info(t_tds *tds)
{
	if (tds->is_in_infile == true)
	{
		tds->left_root->fd_r = tds->fd_r;
		tds->left_root->is_in_infile = true;
		if(tds->infile)
		{
			tds->left_root->infile = ft_strdup(tds->infile);
			if(tds->left_root->infile == NULL)
				return(false);
		}
	}
	if(tds->left_root->is_here_doc)
		tds->left_root->is_here_doc = tds->is_here_doc;
	return(true);
}
static bool create_fake_outfile(t_data *data, t_tds *tds)
{
    char *file;
    int fd;

    file = ft_strjoin(data->pwd, tds->cmd);
    if(!file)
        return(false);
    fd = open(file, O_WRONLY | O_CREAT, S_IRUSR | S_IWUSR);
    if(fd == -1)
        return(false);
    close(fd);
    tds->left_root->outfile = ft_strdup(tds->outfile);
    if(tds->left_root->outfile == NULL)
        return(false);
    return(true);
}

static bool update_redir_outfile(t_tds *tds, t_data *data)
{
	tds->left_root->is_near_pipe = tds->is_near_pipe;
	if(tds->is_in_outfile == false)
    {
		tds->left_root->outfile = ft_strdup(tds->cmd);
        if(tds->left_root->outfile == NULL)
            return(false);
    }
	else
    {
		if(create_fake_outfile(data, tds) == false)
            return(false);
    }
	tds->left_root->is_in_outfile = true;
	if(forward_info(tds) == false)
		return(false);
	return(true);
}
void	manage_outfile(t_tds *tds, t_data *data)
{
	int pid;
	int status;
	int fd;
	char max_path[PATH_MAX];
	char *path;

	if(tds->left_root)
		tds->left_root->code_exit = tds->code_exit;
	if (expand_monitoring(tds, data) == 1)
		return;
	if(is_no_cmd(tds) == true)
	{
		if(tds->left_root && data->is_op == false)
			tds_exec(tds->left_root, data);
		else
		{
			if(getcwd(max_path, PATH_MAX) == NULL)
			{
				tds->code_exit = -1;
				return;
			}
			path = ft_strjoin(max_path, "/");
			path = ft_strjoin(path, tds->cmd);
			fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
			if(fd == -1)
			{
				tds->code_exit = 0;
				return;
			}
			tds->code_exit = 0;
			close(fd);
			return;
		}
		if(getcwd(max_path, PATH_MAX) == NULL)
			{
				tds->code_exit = -1;
				return;
			}
			path = ft_strjoin(max_path, "/");
			path = ft_strjoin(path, tds->cmd);
			fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
			if(fd == -1)
			{
				tds->code_exit = 0;
				return;
			}
			tds->code_exit = 0;
			close(fd);
			return;
	}
	if(update_redir_outfile(tds, data) == true)
	{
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
	else
		tds->code_exit = -1;
}
