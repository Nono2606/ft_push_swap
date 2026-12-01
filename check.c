/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nhussene <nhussene@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 07:59:18 by vsimonpi          #+#    #+#             */
/*   Updated: 2026/12/01 13:54:22 by nhussene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	str_to_int(char *s, int *out)
{
	long	n;
	int		sign;
	int		i;

	sign = 1;
	i = 0;
	if (s[i] == '-')
		sign = -1;
	if (s[i] == '+' || s[i] == '-')
		i++;
	if (s[i] < '0' || s[i] > '9')
		return (0);
	n = 0;
	while (s[i] >= '0' && s[i] <= '9')
	{
		n = n * 10 + (s[i] - '0');
		if (sign * n > INT_MAX || sign * n < INT_MIN)
			return (0);
		i++;
	}
	if (s[i] != '\0')
		return (0);
	*out = (int)(sign * n);
	return (1);
}

int	is_duplicate(t_ps *ps, int n)
{
	int	i;

	i = 0;
	while (i < ps->size_a)
	{
		if (ps->a[i] == n)
			return (1);
		i++;
	}
	return (0);
}
