#include "libft.h"
#include "minishell.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// char *heredoc_expand(char *str, t_data *data)
// {
//
// }

static t_heredoc_data	*heredoc_data(char *stop)
{
	t_heredoc_data	*hd;
	t_heredoc_data	*head;
	char			buf[128];
	int				n;

	hd = calloc(sizeof(t_heredoc_data), 1);
	if (!hd)
		return (NULL);
	head = hd;
	write(STDOUT_FILENO, "> ", 2);
	n = read(STDIN_FILENO, buf, 127);
	buf[n] = '\0';
	hd->input = malloc(sizeof(char) * n);
	if (!hd->input)
		return (NULL);
	ft_strlcpy(hd->input, buf, n);
	while (n > 0 && buf[0] != '\0' && ft_strncmp(buf, stop, ft_strlen(stop)) != 0)
	{
		hd->next = calloc(sizeof(t_heredoc_data), 1);
		if (!hd)
			return (NULL);
		hd = hd->next;
		hd->input = malloc(sizeof(char) * n);
		// hd_expnad
		if (!hd->input)
			return (NULL);
		ft_strlcpy(hd->input, buf, n);
		write(STDOUT_FILENO, "> ", 2);
		n = read(STDIN_FILENO, buf, 127);
		buf[n] = '\0';
		if (buf[0] == '\0')
			break ;
		if (ft_strncmp(buf, stop, ft_strlen(stop)) == 0)
			break ;
	}
	write(STDOUT_FILENO, "\n", 2);
	return (head);
}

void	manage_here_doc(t_tds *tds, t_data *data)
{
	char	*str;

	tds->hd_data = heredoc_data(tds->cmd);
	if(tds->left_root == NULL)
		return;
	tds->left_root->is_here_doc = true;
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
