#include "expand.h"
#include "libft.h"
#include "minishell.h"
#include <readline/readline.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

static int	heredoc_name(t_tds *tds)
{
	int	i;

	i = 0;
	while (1)
	{
		tds->infile = ft_itoa(getpid() + i++);
		if (!tds->infile)
			return (1);
		tds->fd_r = open(tds->infile, O_WRONLY | O_CREAT | O_EXCL, 0644);
		if (tds->fd_r != -1 && tds->fd_r != EEXIST)
		{
			if (tds->left_root != NULL)
			{
				tds->left_root->is_here_doc = true;
				tds->left_root->fd_r = tds->fd_r;
				tds->left_root->infile = ft_strdup(tds->infile);
				free(tds->infile);
				if (!tds->left_root->infile)
					return (1);
			}
			break ;
		}
		free(tds->infile);
	}
	return (0);
}

static bool	is_expand(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == '$' && (size_t)ft_strchr("\'\" $", str[i + 1]) == 0)
			return (true);
		i++;
	}
	return (false);
}

static int	heredoc_data(char *stop, t_tds *tds, t_data *data)
{
	char	*buf;
	int		size;
	bool	valid;

	size = 0;
	valid = true;
	if (heredoc_name(tds) == 1)
		return (1);
	while (1)
	{
		buf = readline("> ");
		if (!buf)
			break ;
		if (ft_strncmp(buf, stop, ft_strlen(stop) + 1) == 0)
		{
			free(buf);
			break ;
		}
		if (tds->heredoc_expand == true && is_expand(buf) == true)
		{
			buf = expand_heredoc(buf, data, &valid, &size);
			if (valid == false)
				return (1);
			write(tds->fd_r, buf, size);
		}
		else
			write(tds->fd_r, buf, ft_strlen(buf));
		write(tds->fd_r, "\n", 1);
		free(buf);
	}
	return (0);
}

void	manage_here_doc(t_tds *tds, t_data *data)
{
	if (expand_monitoring(tds, data) == 1)
		return ;
	if (heredoc_data(tds->cmd, tds, data) == 1)
		return ;
	if (!tds->left_root)
	{
		unlink(tds->infile);
		free(tds->infile);
		return ;
	}
	close(tds->fd_r);
	tds_exec(tds->left_root, data);
}

// void	manage_here_doc(t_tds *tds, t_data *data)
// {
// int		i;
// char	*str;
//
// i = 1;
// while (1)
// {
// tds->infile = ft_itoa(getpid() + i);
// tds->fd_r = open(tds->infile, O_WRONLY | O_CREAT | O_EXCL, 0644);
// if (tds->fd_r != -1 && tds->fd_r != EEXIST)
// {
// while (1)
// {
// str = readline("> ");
// if (ft_strncmp(str, tds->cmd, ft_strlen(str) + 1) == 0)
// break ;
// str = heredoc_expand()
// write(tds->fd_r, str, ft_strlen(str));
// write(tds->fd_r, "\n", 1);
// }
// if (!tds->left_root)
// {
// unlink(tds->infile);
// free(tds->infile);
// return ;
// }
// tds->left_root->is_here_doc = true;
// tds->left_root->fd_r = tds->fd_r;
// tds->left_root->infile = tds->infile;
// break ;
// }
// free(tds->infile);
// i++;
// }
// tds_exec(tds->left_root, data);
// }
