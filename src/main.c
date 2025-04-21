#include "minishell.h"

int	main(int ac, char **av, char **env)
{
	t_data *data;
	(void)av;
	(void)ac;

	data = malloc(sizeof(t_data));
	if(!data)
		return(0); //TODO /**Un bon retour d'erreur */ 
	if(!init_env(data, env))
		return(-1);
	if(!init_data(data))
		return(-1);
	prompt_display(data);
	return (0);
}


//Norm
//Exec qui fonctionne 
//Parentheses
//gerer variable env ''
//Refaire les buit in et les mettre dans l'exec