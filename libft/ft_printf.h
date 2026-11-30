/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vsimonpi <vsimonpi@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 13:20:17 by vsimonpi          #+#    #+#             */
/*   Updated: 2026/11/24 13:46:50 by vsimonpi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>
# include <stdlib.h>
# include <unistd.h>

int	ft_printf(const char *format, ...);
int	print_format(const char *format, int *i, va_list *args);
int	handle_format(char specifier, va_list *args);

int	print_char(int c);
int	print_string(char *str);
int	print_number(int n);
int	print_base(unsigned long n, const char *base);
int	print_pointer(void *ptr);

#endif