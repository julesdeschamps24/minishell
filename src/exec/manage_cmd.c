#include "minishell.h"

static char *find_valid_path(char *cmd, char **part_path)
{
    char *path;
    int i = 0;

    while (part_path[i])
    {
        path = ft_strjoin(part_path[i], cmd);
        if (access(path, X_OK) == 0)
        {
            return path;
        }
        free(path);
        i++;
    }
    return NULL;
}

static char *check_path_env(char *cmd, t_data *data, int *no_path)
{
    char **part_path;
    char *path;

    part_path = ft_split(data->path + 5, ':');
    cmd = ft_strjoin("/", cmd);
    if (!part_path || !cmd)
    {
        (*no_path) = -1;
        return NULL;
    }
    path = find_valid_path(cmd, part_path);
    if (path)
    {
        free_array(part_path);
        (*no_path) = 0;
        return path;
    }

    (*no_path) = 1;
    return NULL;
}


static char	*check_path(char *cmd, t_data *data)
{
	char	*path;
	int		no_path;
	char	pwd[PATH_MAX];

	no_path = 0;
	if (ft_strchr(cmd, (int) '/') != NULL)
		return (cmd);
	if (data->path != NULL)
	{
		path = check_path_env(cmd, data, &no_path);
		if (no_path == -1 || (!path && no_path ==1))
			return (NULL);
		if (no_path == 0)
			return (path);
	}
	if (!getcwd(pwd, PATH_MAX))
		return (NULL);
	cmd = ft_strjoin(cmd, "/");
	if (!cmd)
		return (NULL);
	path = ft_strjoin(pwd, cmd);
	if (!path)
		return (NULL);
	return (path);
}

static int	do_access(char *path, char *cmd)
{
	if (!path)
	{
		printf("%s: No such file or directory\n", cmd);
		close(STDIN_FILENO);
		return (0);
	}
	if (access(path, X_OK) == 0)
		return (1);
	return (0);
}

static bool change_fd(t_tds *tds, t_data *data)
{
	if(tds->fd_rr)
	{
		tds->fd_rr = ft_strjoin(data->pwd, tds->fd_rr);
		tds->fd_r = open(tds->fd_rr, O_RDONLY | O_CREAT , S_IRUSR | S_IWUSR);
		if(tds->fd_r == -1)
		{
			perror("open");
			return(false);
		}
	}
	if(tds->fd_ww)
	{
		tds->fd_ww = ft_strjoin(data->pwd, tds->fd_ww);
		tds->fd_w = open(tds->fd_ww, O_WRONLY | O_CREAT , S_IRUSR | S_IWUSR);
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
	return(true);
}

void	manage_cmd(t_tds *tds, t_data *data)
{
	pid_t	pid;
	char	*path;

	pid = fork();
	if (pid == -1)
		exit(-1);
	tds->pid = pid;
	if (pid == 0)
	{
		if(!change_fd(tds, data))
			exit(0);
		if (is_built_in(tds, data) == true)
			manage_built_in(tds, data);
		else
		{
			// TODO Check si path est a null et protect sinon SEGFAULT
			path = check_path(tds->cmd, data);
			if (do_access(path, tds->cmd) == 1)
				execve(path, tds->arg, data->env);
		}
	}
	// else
	// 	waitpid(pid, 0, 0);
}
