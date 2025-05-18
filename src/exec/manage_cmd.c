#include "minishell.h"

static int	fill_heredoc_fd(t_tds *tds)
{
	int	i;

	i = 0;
	while (1 && i++)
	{
		tds->infile = ft_itoa(getpid() + i);
		if (!tds->infile)
			return (1);
		tds->fd_r = open(tds->infile, O_WRONLY | O_CREAT | O_EXCL, 0644);
		if (tds->fd_r != -1 && tds->fd_r != EEXIST)
		{
			if (!tds->left_root)
			{
				unlink(tds->infile);
				free(tds->infile);
				return (0);
			}
			tds->left_root->is_here_doc = true;
			tds->left_root->fd_r = tds->fd_r;
			tds->left_root->infile = tds->infile;
			break ;
		}
		free(tds->infile);
	}
	return (0);
}

static bool	change_fd(t_tds *tds, t_data *data)
{
	// if (tds->is_here_doc == true)
		// fill_heredoc_fd(tds);
	if (tds->infile)
	{
		tds->infile = ft_strjoin(data->pwd, tds->infile);
		tds->fd_r = open(tds->infile, O_RDONLY | O_CREAT, S_IRUSR | S_IWUSR);
		if (tds->fd_r == -1)
		{
			perror("open");
			return (false);
		}
	}
	if (tds->outfile)
	{
		tds->outfile = ft_strjoin(data->pwd, tds->outfile);
		tds->fd_w = open(tds->outfile, O_WRONLY | O_CREAT, S_IRUSR | S_IWUSR);
		if (tds->fd_w == -1)
		{
			perror("open");
			return (false);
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
	if (tds->is_here_doc == true)
	{
		unlink(tds->infile);
		free(tds->infile);
	}
	if (tds->fd_to_close != -2)
		close(tds->fd_to_close);
	return (true);
}

void	manage_cmd(t_tds *tds, t_data *data)
{
	pid_t	pid;
	char	*path;

	if (expand_monitoring(tds, data) == 1)
		return ;
	if (is_built_in(tds, data) == true && tds->is_near_pipe == false)
	{
		if (!change_fd(tds, data))
		{
			data->exit_code = 1;
			return ;
		}
		manage_built_in(tds, data);
		return ;
	}
	pid = fork();
	if (pid == -1)
		exit(-1);
	tds->pid = pid;
	if (pid == 0)
	{
		path = check_path(tds->arg[0], data);
		if (is_built_in(tds, data) == false && !path)
			ft_printf_err("%s: command not found\n", tds->arg[0]);
		else
		{
			if (!change_fd(tds, data))
			{
				data->exit_code = 1;
				return ;
			}
			if (is_built_in(tds, data) == true)
			{
				free(path);
				manage_built_in(tds, data);
				exit(0);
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
