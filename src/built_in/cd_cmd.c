#include "minishell.h"

//Prend le dir actuel, update le old et l'actuel pwd
	//FALSE = Erreur TRUE = Success
bool cd_cmd(t_data *data, t_tds *tds)
{
	int dir;
	char *path[PATH_MAX];

	getcwd(data->old_pdw, PATH_MAX);
	if(data->old_pdw == NULL)
		return(FALSE);
	dir = chdir(tds->arg[1]);
	if(dir == -1)
		data->exit_code = 1;
	else if(dir == 0)
	{
		data->exit_code = 0;
		if(getcwd(path, PATH_MAX) == NULL)
			return(FALSE);
		data->pwd = ft_strdup(path);
		if(data->pwd == NULL)
			return(FALSE);
	}
	return(TRUE);
}
