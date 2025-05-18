#include "libft.h"
#include "minishell.h"
#include <readline/readline.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// char *heredoc_expand(char *str, t_data *data)
// {
//
// }

static int heredoc_name(t_tds *tds)
{
	int	i;

	i = 0;
	while (1)
	{
		tds->infile = ft_itoa(getpid() + i);
		if (!tds->infile)
			return (1);
		tds->fd_r = open(tds->infile, O_WRONLY | O_CREAT | O_EXCL, 0644);
		if (tds->fd_r != -1 && tds->fd_r != EEXIST)
		{
			if(tds->left_root != NULL)
			{
				tds->left_root->is_here_doc = true;
				tds->left_root->fd_r = tds->fd_r;
				tds->left_root->infile = tds->infile;
			}
			break ;
		}
		i++;
		free(tds->infile);
	}
	return (0);
}

static int heredoc_data(char *stop, t_tds *tds)
{
	char			*buf;

	if(heredoc_name(tds) == 1)
		return (1);
	while(1)
	{
		buf = readline("> ");
		if(!buf)
			break;
		if(ft_strncmp(buf, stop, ft_strlen(stop) + 1) == 0)
		{
			free(buf);
			break;
		}
		write(tds->fd_r, buf, ft_strlen(buf));
		write(tds->fd_r, "\n", 1);
		free(buf);
	}
	return (0);
}

void	manage_here_doc(t_tds *tds, t_data *data)
{
	if(heredoc_data(tds->cmd, tds) == 1)
		return;
	if (!tds->left_root)
	{
		unlink(tds->infile);
		free(tds->infile);
		return;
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
