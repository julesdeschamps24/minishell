/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: judescha <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/26 04:14:15 by judescha          #+#    #+#             */
/*   Updated: 2025/02/05 01:32:32 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"
#include "libft.h"

static int	else_percent(int i, char input)
{
	i += write(1, "%", 1);
	i += write(1, &(input), 1);
	return (i);
}

static int	input_type(const char *input, va_list args)
{
	int	i;

	i = 0;
	if (*input == 'c')
		i += ft_printf_c(va_arg(args, int));
	else if (*input == 's')
		i += ft_printf_s(va_arg(args, char *));
	else if (*input == 'p')
		i += ft_printf_p(va_arg(args, void *));
	else if (*input == 'd' || *input == 'i')
		i += ft_printf_d_i(va_arg(args, int));
	else if (*input == 'u')
		i += ft_printf_u(va_arg(args, unsigned int));
	else if (*input == 'x')
		i += ft_printf_x(va_arg(args, unsigned int));
	else if (*input == 'X')
		i += ft_printf_upper_x(va_arg(args, unsigned int));
	else
		i += ft_printf_c('%');
	return (i);
}

int	ft_printf(const char *input, ...)
{
	va_list	args;
	size_t	i;

	i = 0;
	if (!input)
		return (-1);
	va_start(args, input);
	while (*input != '\0')
	{
		if (*input == '%')
		{
			input++;
			if (*input == '\0')
				return (-1);
			if (ft_strchr("cspdiuxX%", *input))
				i += input_type(input, args);
			else
				i = else_percent(i, *input);
		}
		else
			i += ft_printf_c(*input);
		input++;
	}
	va_end(args);
	return (i);
}
