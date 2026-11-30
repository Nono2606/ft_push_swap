/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_pointer.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vsimonpi <vsimonpi@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 14:33:58 by vsimonpi          #+#    #+#             */
/*   Updated: 2026/11/23 14:34:30 by vsimonpi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	print_pointer(void *ptr)
{
	unsigned long	addr;
	int				count;
	int				ret;

	if (!ptr)
	{
		ret = print_string("(nil)");
		return (ret);
	}
	addr = (unsigned long)ptr;
	count = 0;
	ret = write(1, "0x", 2);
	if (ret != 2)
		return (-1);
	count += 2;
	ret = print_base(addr, "0123456789abcdef");
	if (ret == -1)
		return (-1);
	count += ret;
	return (count);
}
