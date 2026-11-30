/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_base.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vsimonpi <vsimonpi@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 13:27:51 by vsimonpi          #+#    #+#             */
/*   Updated: 2026/11/23 16:04:18 by vsimonpi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static size_t	ft_strlen(const char *str)
{
	size_t	i;

	i = 0;
	while (str[i] != '\0')
		i++;
	return (i);
}

int	print_base(unsigned long n, const char *base)
{
	int	len;
	int	count;
	int	ret;

	if (!base)
		return (-1);
	len = ft_strlen(base);
	if (len < 2)
		return (-1);
	count = 0;
	if (n >= (unsigned long)len)
	{
		ret = print_base(n / len, base);
		if (ret == -1)
			return (-1);
		count += ret;
	}
	if (write(1, &base[n % len], 1) == -1)
		return (-1);
	count++;
	return (count);
}
