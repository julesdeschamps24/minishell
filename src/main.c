#include "minishell.h"

int status_signal = 0;

int	main(int ac, char **av, char **env)
{
	t_data	*data;

	(void)av;
	(void)ac;
	data = ft_calloc(sizeof(t_data), 1);
	if (!data)
		return (0);
	// signal_init(data);
	if (init_env(data, env) == 1)
		return (-1);
	if (!init_data(data))
		return (-1);
	signal_init();
	prompt_display(data);
	return (0);
}
