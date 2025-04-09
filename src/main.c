#include "minishell.h"

int	main(int ac, char **av, char **env)
{
	t_data *data;
	(void)av;
	(void)ac;
	(void)env;

	data = malloc(sizeof(t_data));
	if(!data)
		return(0); //TODO /**Un bon retour d'erreur */ 
	if(!init_env(data, env))
		return(-1);
	init_fake_tds(data);
	tds_exec(data->tds, data);
	return (0);
}
