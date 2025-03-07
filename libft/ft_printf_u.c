/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_u.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: judescha <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/28 01:55:31 by judescha          #+#    #+#             */
/*   Updated: 2024/10/28 06:04:13 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static void	ft_putchar(int u)
{
	char	i;

	i = u + 48;
	write(1, &i, 1);
}

static int	size_need(unsigned int u)
{
	int	i;

	i = 0;
	if (u == 0)
		return (1);
	while (u != 0)
	{
		if (u <= 9)
			u = 0;
		else
			u /= 10;
		i++;
	}
	return (i);
}

int	ft_printf_u(unsigned int u)
{
	int	i;

	i = size_need(u);
	if (u <= 9)
		ft_putchar(u);
	else
	{
		ft_printf_u(u / 10);
		ft_printf_u(u % 10);
	}
	return (i);
}
