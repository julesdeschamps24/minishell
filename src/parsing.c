#include "error.h"
#include "libft.h"
#include "minishell.h"
#include "tokenization.h"
#include <readline/chardefs.h>
#include <stdio.h>
#include <stdlib.h>

static int	set_arg(char *arg)
{
	t_token_type	*state;

	state = malloc(sizeof(t_token_type) * 1);
	if (!state)
		exit_msg(MEM_ALLOC_MSG, state, 1, 0);
	state->tok_type = WORD;
	state->state = NORMAL;
	state->content = NULL;
	if (!state->content)
		exit_msg(MEM_ALLOC_MSG, state, 1, 1);
	free(state);
}

int	parsing(char *prompt)
{
	char	**args;
	int		i;

	i = 0;
	args = ft_split_space(prompt);
	while (args[i])
	{
		set_arg(args[i]);
		i++;
	}
	free_s_array(args);
}
