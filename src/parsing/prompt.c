#include "minishell.h"
#include "tokenization.h"
#include <readline/history.h>
#include <stdio.h>
#include <stdlib.h>

// put in exec when all open because of heredoc

int	prompt_display(t_data *data)
{
	char	*prompt;
	int exit_code;

	while (1)
	{
		prompt = readline("[minishell] > ");
		if (!prompt || prompt == NULL)
		{
			if (prompt == NULL)
				printf("exit\n");
			break ;
		}
		if (*prompt)
		{
			handle_command(prompt, data);
		}
	}
	clear_history();
	exit_code = data->exit_code;
	free_data(data);
	return (exit_code);
}
