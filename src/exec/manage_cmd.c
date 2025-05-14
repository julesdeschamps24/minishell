#include "minishell.h"

static bool change_fd(t_tds *tds, t_data *data)
{
	if(tds->infile)
	{
		tds->infile = ft_strjoin(data->pwd, tds->infile);
		tds->fd_r = open(tds->infile, O_RDONLY | O_CREAT , S_IRUSR | S_IWUSR);
		if(tds->fd_r == -1)
		{
			perror("open");
			return(false);
		}
	}
	if(tds->outfile)
	{
		tds->outfile = ft_strjoin(data->pwd, tds->outfile);
		tds->fd_w = open(tds->outfile, O_WRONLY | O_CREAT , S_IRUSR | S_IWUSR);
		if(tds->fd_w == -1)
		{
			perror("open");
			return(false);
		}
	}
	if (tds->fd_r != -2)
	{
		dup2(tds->fd_r, STDIN_FILENO);
		close(tds->fd_r);
	}
	if (tds->fd_w != -2)
	{
		dup2(tds->fd_w, STDOUT_FILENO);
		close(tds->fd_w);
	}
	if(tds->is_here_doc == true)
	{
		unlink(tds->infile);
		free(tds->infile);
	}
	return(true);
}

// void	manage_cmd(t_tds *tds, t_data *data)
// {
// 	pid_t	pid;
// 	char	*path;

// 	if(is_built_in(tds, data) == true && tds->is_near_pipe == false)
// 	{
// 		if(!change_fd(tds, data))
// 		{
// 			data->exit_code = 1;
// 			return;
// 		}
// 		manage_built_in(tds, data);
// 		return;
// 	}
	
// 	pid = fork();
// 	if (pid == -1)
// 		exit(-1);
// 	tds->pid = pid;

// 	if (pid == 0)
// 	{
// 		if()
// 		if(!change_fd(tds, data))
// 		{
// 			data->exit_code = 1;
// 			return;
// 		}
// 		if (is_built_in(tds, data) == true)
// 			manage_built_in(tds, data);
// 		else
// 		{
// 			// TODO Check si path est a null et protect sinon SEGFAULT
// 			path = check_path(tds->cmd, data);
// 			if (do_access(path, tds->cmd) == 1)
// 				execve(path, tds->arg, data->env);
// 			exit(1);
// 		}
// 	}
// }



void	manage_cmd(t_tds *tds, t_data *data)
{
	pid_t	pid;
	char	*path;

	if(is_built_in(tds, data) == true && tds->is_near_pipe == false)
	{
		if(!change_fd(tds, data))
		{
			data->exit_code = 1;
			return;
		}
		manage_built_in(tds, data);
		return;
	}
	
	pid = fork();
	if (pid == -1)
		exit(-1);
	tds->pid = pid;

	if (pid == 0)
	{
		path = check_path(tds->cmd, data);
		if(is_built_in(tds, data) == false && !path)
			printf("%s: command not found\n", tds->cmd);
		else
		{
			if(!change_fd(tds, data))
			{
				data->exit_code = 1;
				return;
			}
			if (is_built_in(tds, data) == true)
			{
				free(path);
				manage_built_in(tds, data);
			}
			else
			{
				// TODO Check si path est a null et protect sinon SEGFAULT
				if (do_access(path, tds->cmd) == 1)
					execve(path, tds->arg, data->env);
				exit(1);
			}
		}
	}
}
