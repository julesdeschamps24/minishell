/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_d_i.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: judescha <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/28 01:46:13 by judescha          #+#    #+#             */
/*   Updated: 2024/10/28 01:50:10 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static void	ft_putchar(int d)
{
	char	i;

	i = d + 48;
	write(1, &i, 1);
}

static int	size_need(int n)
{
	int	i;

	i = 0;
	if (n == -2147483648)
		i = 11;
	while (n != -2147483648)
	{
		if (n < 0)
			n *= -1;
		else if (n <= 9)
			n = -2147483648;
		else
			n /= 10;
		i++;
	}
	return (i);
}

int	ft_printf_d_i(int d)
{
	int	i;

	i = size_need(d);
	if (d == -2147483648)
	{
		write(1, "-2147483648", 11);
		return (i);
	}
	if (d < 0)
	{
		write(1, "-", 1);
		d *= -1;
	}
	if (d <= 9)
		ft_putchar(d);
	else
	{
		ft_printf_d_i(d / 10);
		ft_printf_d_i(d % 10);
	}
	return (i);
}
