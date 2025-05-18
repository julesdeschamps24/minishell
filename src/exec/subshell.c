#include "libft.h"
#include "minishell.h"
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>

t_data *init_subshell_data(char **env)
{
// 
	t_data	*data;

	data = ft_calloc(sizeof(t_data), 1);
	if (!data)
		return (0);
	// signal_init(data);
	if (init_env(data, env) == 1)
		return (NULL);
	if (!init_data(data))
		return (NULL);
	signal_init();
	return (data);
}

// int child_process(char *str, int *pipefd, t_data *isolated)

int subshell(char *str, t_data *data)
{
	// int pipefd[2];
	pid_t pid;
	t_data *isolated;

	isolated = init_subshell_data(data->env);
	// pipe(pipefd);
	pid = fork();
	if(pid == -1)
		return (1);
	if(pid == 0)
	{
		// close(pipefd[0]);
		free_tds(data->tds);
		handle_command(str, isolated);
		// close(pipefd[1]);
		free_data(isolated);
		free_data(data);
		exit(0);
	}
	// close(pipefd[1]);
	free_data(isolated);
	waitpid(-1, NULL, 0);
	// close(pipefd[0]);
	return (0);
}
