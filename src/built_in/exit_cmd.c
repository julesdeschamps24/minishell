#include "minishell.h"
#include "built_in.h"
#include "libft.h"
#include <readline/history.h>
#include <stdio.h>

static void	too_many_args(t_data *data, char **args, int *error)
{
	int	err;

	err = 0;
	if (check_value(args[1], &err, 0) == -257 || err != 0)
	{
		printf("exit: %s : numeric argument required\n", args[1]);
		data->exit_code = 2;
		return;
	}
	data->exit_code = 1;
	printf("exit: too many arguments\n");
	(*error) = -1;
	return ;
}

static void	one_arg(t_tds *tds, char *str)
{
	int	err;

	err = 0;
	tds->code_exit = check_value(str, &err, 0);
	if (tds->code_exit < 0 && tds->code_exit > -256)
		tds->code_exit = 256 + tds->code_exit;
	if (err != 0 || tds->code_exit < 0 || tds->code_exit > 255)
	{
		printf("exit: %s : numeric argument required\n", str);
		tds->code_exit = 2;
	}
	else
		printf("exit\n");
}

bool	exit_cmd(t_tds *tds, t_data *data)
{
	int	nb_args;
	int	error;
	int	code;

	error = 0;
	nb_args = ft_strvlen(tds->arg);
	if (nb_args == 1)
	{
		tds->code_exit = 0;
		printf("exit\n");
	}
	else if (nb_args == 2)
		one_arg(tds, tds->arg[1]);
	else if (nb_args > 2)
		too_many_args(data, tds->arg, &error);
	if (error == -1)
		return (false);
	code = tds->code_exit;
	free_tds(data->tds);
	free_data(data);
	clear_history();
	exit(code);
}
