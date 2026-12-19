/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_output.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ateora <ateora@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/08 12:00:00 by ateora            #+#    #+#             */
/*   Updated: 2025/03/08 12:00:00 by ateora           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_internal.h"
#include <unistd.h>

int	ft_write_char(int character)
{
	unsigned char	output;

	output = (unsigned char)character;
	if (write(1, &output, 1) != 1)
		return (-1);
	return (1);
}

int	ft_write_string(const char *string)
{
	int	count;
	int	result;

	count = 0;
	while (string[count])
	{
		result = ft_write_char(string[count]);
		if (result < 0)
			return (-1);
		count += result;
	}
	return (count);
}

int	ft_write_base(unsigned long number, const char *base)
{
	int	base_length;
	int	count;
	int	result;

	base_length = 0;
	while (base[base_length])
		base_length++;
	count = 0;
	if (number >= (unsigned long)base_length)
	{
		count = ft_write_base(number / base_length, base);
		if (count < 0)
			return (-1);
	}
	result = ft_write_char(base[number % base_length]);
	if (result < 0)
		return (-1);
	return (count + result);
}

int	ft_write_signed(int number)
{
	unsigned int	magnitude;
	int				count;
	int				result;

	count = 0;
	if (number < 0)
	{
		result = ft_write_char('-');
		if (result < 0)
			return (-1);
		count = result;
		magnitude = (unsigned int)(-(number + 1)) + 1U;
	}
	else
		magnitude = (unsigned int)number;
	result = ft_write_base(magnitude, "0123456789");
	if (result < 0)
		return (-1);
	return (count + result);
}

int	ft_write_pointer(void *pointer)
{
	int	count;
	int	result;

	if (!pointer)
		return (ft_write_string("(nil)"));
	count = ft_write_string("0x");
	if (count < 0)
		return (-1);
	result = ft_write_base((unsigned long)pointer, "0123456789abcdef");
	if (result < 0)
		return (-1);
	return (count + result);
}
