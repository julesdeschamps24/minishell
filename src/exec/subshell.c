#include "libft.h"
#include "minishell.h"
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>

// t_data *init_subshell_data()
// {
// 
// }

// int child_process(char *str, int *pipefd, t_data *isolated)

int subshell(char *str, t_data *data)
{
	int pipefd[2];
	pid_t pid;

	pipe(pipefd);
	pid = fork();
	if(pid == -1)
		return (1);
	if(pid == 0)
	{
		close(pipefd[0]);
		dup2(pipefd[1], STDOUT_FILENO);
		handle_command(str, data);
		close(pipefd[1]);
		exit(0);
	}
	close(pipefd[1]);
	waitpid(-1, NULL, 0);
	int n;
	char buf[128];
	
	n = read(pipefd[0], buf, (sizeof(buf) - 1));
	while(n > 0)
	{
		write(1, buf, n);
		n = read(pipefd[0], buf, (sizeof(buf) - 1));
	}
	write(1, buf, n);
	close(pipefd[0]);
	return (0);
}
