/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_internal.h                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ateora <ateora@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/08 12:00:00 by ateora            #+#    #+#             */
/*   Updated: 2025/03/08 12:00:00 by ateora           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_INTERNAL_H
# define FT_PRINTF_INTERNAL_H

# include "ft_printf.h"
# include <stdarg.h>

int	ft_write_char(int character);
int	ft_write_string(const char *string);
int	ft_write_base(unsigned long number, const char *base);
int	ft_write_signed(int number);
int	ft_write_pointer(void *pointer);
int	ft_conversion(char conversion, va_list *arguments);

#endif
