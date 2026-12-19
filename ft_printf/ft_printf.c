/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ateora <ateora@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/08 12:00:00 by ateora            #+#    #+#             */
/*   Updated: 2025/03/08 12:00:00 by ateora           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_internal.h"

static int	ft_process_format(const char **format, va_list *arguments)
{
	int	result;

	if (**format != '%')
		return (ft_write_char(*(*format)++));
	(*format)++;
	if (!**format)
		return (ft_write_char('%'));
	result = ft_conversion(**format, arguments);
	(*format)++;
	return (result);
}

int	ft_printf(const char *format, ...)
{
	va_list	arguments;
	int		count;
	int		result;

	if (!format)
		return (-1);
	va_start(arguments, format);
	count = 0;
	while (*format)
	{
		result = ft_process_format(&format, &arguments);
		if (result < 0)
		{
			va_end(arguments);
			return (-1);
		}
		count += result;
	}
	va_end(arguments);
	return (count);
}
