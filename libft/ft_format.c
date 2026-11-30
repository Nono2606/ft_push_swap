/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_format.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vsimonpi <vsimonpi@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 13:19:10 by vsimonpi          #+#    #+#             */
/*   Updated: 2026/11/24 14:26:37 by vsimonpi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	handle_format(char specifier, va_list *args)
{
	if (specifier == 'c')
		return (print_char(va_arg(*args, int)));
	else if (specifier == 's')
		return (print_string(va_arg(*args, char *)));
	else if (specifier == 'p')
		return (print_pointer(va_arg(*args, void *)));
	else if (specifier == 'd' || specifier == 'i')
		return (print_number(va_arg(*args, int)));
	else if (specifier == 'u')
		return (print_base(va_arg(*args, unsigned int), "0123456789"));
	else if (specifier == 'x')
		return (print_base(va_arg(*args, unsigned int), "0123456789abcdef"));
	else if (specifier == 'X')
		return (print_base(va_arg(*args, unsigned int), "0123456789ABCDEF"));
	else if (specifier == '%')
		return (print_char('%'));
	return (0);
}
