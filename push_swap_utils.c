/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nhussene <nhussene@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 09:20:52 by nhussene          #+#    #+#             */
/*   Updated: 2026/12/02 12:39:04 by nhussene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	is_sorted(t_ps *ps)
{
	int	i;

	i = 0;
	while (i + 1 < ps->size_a)
	{
		if (ps->a[i] > ps->a[i + 1])
			return (0);
		i++;
	}
	return (1);
}

void	set_sign(t_ps *ps, int strat)
{
	if (strat < 1 || strat > 3)
		return ;
	ps->sign = strat;
}

int	index_a(t_ps *ps)
{
	int	*ranked;
	int	i;
	int	size;

	ranked = rank(ps);
	if (!ranked)
		return (0);
	i = 0;
	size = ps->size_a;
	while (i < size)
	{
		ps->a[i] = ranked[i];
		i++;
	}
	free(ranked);
	return (1);
}