/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_p.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: judescha <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/27 02:00:53 by judescha          #+#    #+#             */
/*   Updated: 2024/10/29 04:08:54 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	count_length_of_p(unsigned long long nbr)
{
	int	count;

	count = 0;
	if (nbr == 0)
		return (1);
	while (nbr > 0)
	{
		nbr /= 16;
		count++;
	}
	return (count);
}

static void	ft_putnbr_hex(unsigned long long nbr)
{
	const char	*base = "0123456789abcdef";

	if (nbr >= 16)
		ft_putnbr_hex(nbr / 16);
	write(1, &base[nbr % 16], 1);
}

int	ft_printf_p(void *p)
{
	unsigned long long	address;

	address = (unsigned long long)p;
	if (address == 0)
	{
		write(1, "(nil)", 5);
		return (5);
	}
	else
		write(1, "0x", 2);
	ft_putnbr_hex(address);
	return (count_length_of_p(address) + 2);
}
