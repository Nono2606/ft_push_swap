/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_number.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vsimonpi <vsimonpi@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 13:41:50 by vsimonpi          #+#    #+#             */
/*   Updated: 2026/11/23 16:43:45 by vsimonpi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	print_long(unsigned long nb)
{
	int		count;
	int		ret;
	char	c;

	count = 0;
	if (nb >= 10)
	{
		ret = print_long(nb / 10);
		if (ret == -1)
			return (-1);
		count += ret;
	}
	c = (nb % 10) + '0';
	if (write(1, &c, 1) == -1)
		return (-1);
	count++;
	return (count);
}

int	print_number(int n)
{
	unsigned long	nb;
	int				count;
	int				ret;

	nb = n;
	count = 0;
	if (n < 0)
	{
		if (write(1, "-", 1) == -1)
			return (-1);
		count++;
		nb = (unsigned long)(-(long)n);
	}
	ret = print_long(nb);
	if (ret == -1)
		return (-1);
	return (count + ret);
}
