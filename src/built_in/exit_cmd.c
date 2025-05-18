#include "./minishell.h"
#include "libft.h"
#include <readline/history.h>
#include <stdio.h>

static int check_overflow(char *nptr, int sign)
{
	size_t len;

	len = ft_strlen(nptr);
	if (len < 19)
		return (0);
	if (len > 19)
		return (1);
	if (sign == 0 || sign == 1)
	{
		if (ft_strncmp(nptr, "9223372036854775807", 19) > 0)
			return (1);
	}
	else if (sign == -1)
	{
		if (ft_strncmp(nptr, "9223372036854775808", 19) > 0)
			return (1);
	}
	return (0);
}

static int convert_nb(char *nptr, int *i, long long *nb)
{
	while (nptr[*i] >= '0' && nptr[*i] <= '9')
	{
		*nb = (*nb * 10) + (nptr[*i] - '0');
		(*i)++;
	}
	return(*i);
}
//Check si l'arg donné est valid
static int	check_value(char *nptr, int *error)
{
	int		i;
	long long	nb;
	int		sign;

	sign = 0;
	nb = 0;
	i = 0;
	while ((nptr[i] >= 9 && nptr[i] <= 13) || nptr[i] == 32)
		i++;
	if (nptr[i] == '+' || nptr[i] == '-')
	{
		if (nptr[i] == '-')
			sign = -1;
		if (nptr[i] == '+')
			sign = 1; 
		i++;
	}
	(*error)= check_overflow(nptr+i, sign);
	i = convert_nb(nptr, &i, &nb);
	while ((9 <= nptr[i] && nptr[i] <= 13) || nptr[i] == 32)
		i++;
	if(sign == -1)
		nb *= -1;
	if(i == 0)
		return(-257);
	return (int)(nb % 256);
}
//Agit pour exit avec plsu que 1 arg
static void too_many_args(t_data *data, char **args, int *error)
{
	int err;

	err = 0;
	if(check_value(args[1], &err) == -257 || err != 0)
	{
		printf("exit: %s : numeric argument required\n", args[0]);
		data->exit_code = 2;
		exit(data->exit_code);
	}
	data->exit_code = 1;
	printf("exit: too many arguments\n");
	(*error) = -1;
	return;
}

static void one_arg(t_tds *tds,  char *str)
{
	int err;

	err = 0;
	tds->code_exit = check_value(str, &err);
	if(tds->code_exit < 0 && tds->code_exit > -256)
		tds->code_exit = 256 + tds->code_exit;
	if (err != 0 || tds->code_exit < 0 || tds->code_exit > 255 )
	{
		printf("exit: %s : numeric argument required\n", str);
		tds->code_exit = 2;
	}
	else
		printf("exit\n");
}

//Exit en fonction de l'arg donné
bool exit_cmd(t_tds *tds, t_data *data)
{
	int nb_args;
	int error;
	int code;

	error = 0;
	nb_args =  ft_strvlen(tds->arg);
	// printf("%d\n", nb_args);
	if (nb_args == 1)
	{
		tds->code_exit = 0;
		printf("exit\n");
	}
	else if (nb_args == 2)
		one_arg(tds, tds->arg[1]);
	else if (nb_args > 2)
		too_many_args(data, tds->arg, &error);
	if(error == -1)
		return(false);
	code = tds->code_exit;
	free_tds(data->tds);
	free_data(data);
	clear_history();
	exit(code);
	return(true);
}
