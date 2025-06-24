
#include "minishell.h"
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>

static void	update_following_pipe(t_tds *tds)
{
	if (tds->first_pipe == true)
		tds->left_root->first_pipe = false;
	else
	{
		tds->left_root->first_pipe = false;
	}
}

void	check_return_status(t_tds *tds, int status)
{
	int	code;

	code = WEXITSTATUS(status);
	if (WIFSIGNALED(status) && WTERMSIG(status) == SIGINT)
	{
		write(1, "\n", 1);
		tds->code_exit = 130;
	}
	else if (WIFSIGNALED(status) && WTERMSIG(status) == SIGQUIT)
	{
		write(1, "Quit\n", 5);
		tds->code_exit = 131;
	}
	else
		tds->code_exit = code;
}

static void	return_code(t_tds *tds)
{
	t_tds	*temp;
	int		pid;
	int		status_r;

	status_r = 0;
	temp = tds->right_root;
	while (temp)
	{
		if (temp->cat != IS_CMD)
		{
			if (temp->code_exit != 0)
			{
				tds->code_exit = temp->code_exit;
				return ;
			}
		}
		if (temp->cat == IS_CMD)
			pid = temp->pid_child;
		temp = temp->left_root;
	}
	waitpid(pid, &status_r, 0);
	check_return_status(tds, status_r);
}

int	wait_child(t_tds *tds)
{
	t_tds	*tmp;
	int		status;

	tmp = tds;
	while (tmp)
	{
		if (tmp->cat == IS_CMD)
			tds->pid_child = tmp->pid_child;
		tmp = tmp->left_root;
	}
	waitpid(tds->pid_child, &status, 0);
	return (0);
}

int	first_left_cmd(t_tds *tds, t_data *data)
{
	int	pipe_fd[2];

	pipe(pipe_fd);
	tds->left_root->fd_r = tds->left_root->last_fd;
	tds->left_root->fd_w = pipe_fd[1];
	tds->left_root->fd_to_close = pipe_fd[0];
	tds_exec(tds->left_root, data);
	close(pipe_fd[1]);
	if (tds->left_root->last_fd != -2)
		close(tds->left_root->last_fd);
	tds->last_fd = pipe_fd[0];
	wait_child(tds->left_root);
	return (0);
}


static const char *cat_names[] = {
    "IS_CMD",
    "IS_PIPE",
    "IS_OR",
    "IS_AND",
    "IS_INFILE",
    "IS_OUTFILE",
    "IS_HEREDOC",
    "IS_PARENTHESIS",
    "IS_APPEND"
};

// Fonction d'affichage de la structure t_tds
void printf_tds(const t_tds *tds) {
    if (!tds) {
        printf("t_tds is NULL\n");
        return;
    }
    printf("cmd: %s\n", tds->cmd ? tds->cmd : "(null)");

    printf("args:\n");
    if (tds->arg) {
        for (int i = 0; tds->arg[i]; i++) {
            printf("  arg[%d]: %s\n", i, tds->arg[i]);
        }
    } else {
        printf("  (null)\n");
    }

    printf("fd_r: %d\n", tds->fd_r);
    printf("is_ambigous: %s\n", tds->is_ambigous ? "true" : "false");
    printf("empty_cmd: %s\n", tds->empty_cmd ? "true" : "false");
    printf("is_exit: %s\n", tds->is_exit ? "true" : "false");
    printf("is_here_doc: %s\n", tds->is_here_doc ? "true" : "false");
    printf("heredoc_expand: %s\n", tds->heredoc_expand ? "true" : "false");
    printf("is_append: %s\n", tds->is_append ? "true" : "false");
    printf("is_near_pipe: %s\n", tds->is_near_pipe ? "true" : "false");
    printf("is_in_outfile: %s\n", tds->is_in_outfile ? "true" : "false");
    printf("is_in_infile: %s\n", tds->is_in_infile ? "true" : "false");
    printf("first_pipe: %s\n", tds->first_pipe ? "true" : "false");
    printf("code_exit: %d\n", tds->code_exit);
    printf("pid_child: %d\n", (int)tds->pid_child);
    printf("infile: %s\n", tds->infile ? tds->infile : "(null)");
    printf("outfile: %s\n", tds->outfile ? tds->outfile : "(null)");
    printf("pid: %d\n", (int)tds->pid);
    printf("fd_w: %d\n", tds->fd_w);
    printf("fd_to_close: %d\n", tds->fd_to_close);
    printf("last_fd: %d\n", tds->last_fd);
    printf("cat: %s\n", 
           (tds->cat >= 0 && tds->cat < sizeof(cat_names)/sizeof(*cat_names)) 
           ? cat_names[tds->cat] : "UNKNOWN");
}

int	exec_cmd(t_tds *tds, t_data *data)
{
	int	pipe_fd[2];

	if (tds->left_root->cat != IS_PIPE)
		first_left_cmd(tds, data);
	// else if(tds->left_root == IS_PIPE)
	if (tds->right_root)
	{
		if (tds->first_pipe == false)
			pipe(pipe_fd);
		tds->right_root->fd_r = tds->last_fd;
		if (tds->first_pipe == false)
		{
			tds->right_root->fd_w = pipe_fd[1];
			tds->right_root->fd_to_close = pipe_fd[0];
		}
		tds_exec(tds->right_root, data);
		if (tds->first_pipe == false)
			close(pipe_fd[1]);
		if (tds->last_fd != -2)
			close(tds->last_fd);
		if (tds->first_pipe == false)
			tds->last_fd = pipe_fd[0];
		wait_child(tds->right_root);
	}
	return (0);
}

void	manage_pipe(t_tds *tds, t_data *data)
{
	update_following_pipe(tds);
	if (tds->left_root->cat == IS_PIPE)
		tds_exec(tds->left_root, data);
	exec_cmd(tds, data);
}
