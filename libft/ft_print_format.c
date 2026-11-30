/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_format.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vsimonpi <vsimonpi@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 13:44:31 by vsimonpi          #+#    #+#             */
/*   Updated: 2026/11/24 13:44:47 by vsimonpi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	print_format(const char *format, int *i, va_list *args)
{
	int	ret;

	if (format[*i] == '%')
	{
		(*i)++;
		if (format[*i] == '\0')
			return (-1);
		ret = handle_format(format[*i], args);
	}
	else
		ret = write(1, &format[*i], 1);
	return (ret);
}
