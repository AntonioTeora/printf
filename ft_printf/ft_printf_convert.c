/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_convert.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ateora <ateora@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/08 12:00:00 by ateora            #+#    #+#             */
/*   Updated: 2025/03/08 12:00:00 by ateora           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_internal.h"

static int	ft_convert_char_string(char conversion, va_list *arguments)
{
	char	*string;

	if (conversion == 'c')
		return (ft_write_char(va_arg(*arguments, int)));
	string = va_arg(*arguments, char *);
	if (!string)
		string = "(null)";
	return (ft_write_string(string));
}

static int	ft_convert_integer(char conversion, va_list *arguments)
{
	unsigned int	number;

	if (conversion == 'd' || conversion == 'i')
		return (ft_write_signed(va_arg(*arguments, int)));
	number = va_arg(*arguments, unsigned int);
	return (ft_write_base(number, "0123456789"));
}

static int	ft_convert_hex(char conversion, va_list *arguments)
{
	unsigned int	number;

	number = va_arg(*arguments, unsigned int);
	if (conversion == 'x')
		return (ft_write_base(number, "0123456789abcdef"));
	return (ft_write_base(number, "0123456789ABCDEF"));
}

int	ft_conversion(char conversion, va_list *arguments)
{
	if (conversion == 'c' || conversion == 's')
		return (ft_convert_char_string(conversion, arguments));
	if (conversion == 'p')
		return (ft_write_pointer(va_arg(*arguments, void *)));
	if (conversion == 'd' || conversion == 'i' || conversion == 'u')
		return (ft_convert_integer(conversion, arguments));
	if (conversion == 'x' || conversion == 'X')
		return (ft_convert_hex(conversion, arguments));
	if (conversion == '%')
		return (ft_write_char('%'));
	if (ft_write_char('%') < 0)
		return (-1);
	if (ft_write_char(conversion) < 0)
		return (-1);
	return (2);
}
