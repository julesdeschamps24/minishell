#include "minishell.h"

int	main(int ac, char **av, char **env)
{
	t_data *data;
	(void)av;
	(void)ac;
	(void)env;

	// data = malloc(sizeof(t_data));
	// if(!data)
		// return(0); //TODO /**Un bon retour d'erreur */ 
	prompt_display();

	return (0);
}
