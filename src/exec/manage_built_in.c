#include "minishell.h"

// Dit si la cmd rentree est un built_in ou non
bool	is_built_in(t_tds *tds, t_data *data)
{
	int	i;

	i = 0;
	while (data->built_in_name[i])
	{
		if (ft_strcmp(tds->cmd, data->built_in_name[i]) == 0)
			return (true);
		i++;
	}
	return (false);
}

void	manage_built_in(t_tds *tds, t_data *data)
{
	if (tds->fd_w != -2 || tds->fd_r != -2)
		close(STDIN_FILENO);
	if (ft_strcmp(tds->arg[0], "cd") == 0)
		cd_cmd(data, tds);
	else if (ft_strcmp(tds->arg[0], "echo") == 0)
		echo_cmd(tds);
	else if (ft_strcmp(tds->arg[0], "env") == 0)
		env_cmd(tds, data);
	else if (ft_strcmp(tds->arg[0], "exit") == 0)
		exit_cmd(tds, data);
	else if (ft_strcmp(tds->arg[0], "export") == 0)
		export_cmd(tds, data);
	else if (ft_strcmp(tds->arg[0], "unset") == 0)
		unset_cmd(tds, data);
}
