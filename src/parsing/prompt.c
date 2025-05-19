#include "minishell.h"
#include "free.h"
#include "tokenization.h"
#include <readline/history.h>
#include <stdio.h>
#include <stdlib.h>

// put in exec when all open because of heredoc

int	prompt_display(t_data *data)
{
	char	*input;
	int		exit_code;

	while (1)
	{
		input = readline("[minishell] > ");
		if (!input || input == NULL)
		{
			if (input == NULL)
				printf("exit\n");
			break ;
		}
		handle_command(input, data);
	}
	clear_history();
	exit_code = data->exit_code;
	free_data(data);
	return (exit_code);
}
