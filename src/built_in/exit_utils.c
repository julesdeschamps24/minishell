/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:41:39 by adrouin           #+#    #+#             */
/*   Updated: 2025/05/30 16:41:48 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "built_in.h"
#include "libft.h"
#include "minishell.h"
#include <readline/history.h>

static int	check_overflow(char *nptr, int sign)
{
	size_t	len;

	len = ft_strlen(nptr);
	if (ft_isdigit(nptr[0]) == 0)
		return (1);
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

static int	convert_nb(char *nptr, int *i, long long *nb)
{
	while (nptr[*i] >= '0' && nptr[*i] <= '9')
	{
		*nb = (*nb * 10) + (nptr[*i] - '0');
		(*i)++;
	}
	return (*i);
}

int	check_value(char *nptr, int *error, int i)
{
	long long	nb;
	int			sign;

	sign = 0;
	nb = 0;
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
	(*error) = check_overflow(&nptr[i], sign);
	i = convert_nb(nptr, &i, &nb);
	while ((9 <= nptr[i] && nptr[i] <= 13) || nptr[i] == 32)
		i++;
	if (sign == -1)
		nb *= -1;
	if (i == 0)
		return (-257);
	return ((int)(nb % 256));
}
