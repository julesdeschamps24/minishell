/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit_cmd.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <adrouin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/14 14:11:50 by adrouin           #+#    #+#             */
/*   Updated: 2025/03/23 01:08:53 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "./minishell.h"


int check_overflow(char *nptr, int sign)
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

int	count_args(char *nptr)
{
	int	i;

	i = 0;
	if (!nptr || !nptr[i])
		return (0);
	while ((nptr[i] >= 9 && nptr[i] <= 13) || nptr[i] == 32)
		i++;
	if (!nptr[i])
		return (0);
	if (nptr[i] == '+' || nptr[i] == '-')
		i++;
	if (!nptr[i])
		return (0);
	while (nptr[i] >= '0' && nptr[i] <= '9')
		i++;
	while ((9 <= nptr[i] && nptr[i] <= 13) || nptr[i] == 32)
		i++;
	if (nptr[i])
		return (2);
	return (1);
}

int convert_nb(char *nptr, int *i, long long *nb)
{
	while (nptr[*i] >= '0' && nptr[*i] <= '9')
	{
		*nb = (*nb * 10) + (nptr[*i] - '0');
		(*i)++;
	}
	return(*i);
}

int	check_value(char *nptr, int *error)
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

void too_many_args(t_data *data, char *code, int *error)
{
	char **args;
	int err;

	err = 0;
	args = ft_split_space(code);
	if(check_value(args[0], &err) == -257 || err != 0)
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

void one_arg(t_data *data,  char *code)
{
	int err;

	err = 0;
	data->exit_code = check_value(code, &err);
	if(data->exit_code < 0 && data->exit_code > -256)
		data->exit_code = 256 + data->exit_code;
	if (err != 0 || data->exit_code < 0 || data->exit_code > 255 )
	{
		printf("exit: %s : numeric argument required\n", code);
		data->exit_code = 2;
	}
	else
		printf("exit\n");
}

void	exit_cmd(t_data *data, char *code)
{
	int	nb_args;
	int error;
	
	error = 0;
	nb_args = count_args(code);
	if (nb_args == 0)
	{
		data->exit_code = 0;
		printf("exit\n");
	}
	else if (nb_args == 1)
		one_arg(data, code);
	else if (nb_args > 1)
		too_many_args(data, code, &error);
	if(error == -1)
		return;
	exit(data->exit_code);
}
