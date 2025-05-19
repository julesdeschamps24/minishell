#include "error.h"
#include "free.h"
#include "minishell.h"
#include <stdlib.h>

int	g_status_signal = 0;

int	main(int ac, char **av, char **env)
{
	t_data	*data;
	int		code;

	(void)av;
	if (ac != 1)
		return (error_msg(ARG_NUMBER, NULL, 0));
	data = ft_calloc(sizeof(t_data), 1);
	if (!data)
		return (ENOMEM);
	if (init_env(data, env) == 1)
		return (-1);
	if (!init_data(data))
		return (-1);
	signal_init();
	code = prompt_display(data);
	return (code);
}
