/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_complex.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nhussene <nhussene@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 13:37:02 by nhussene          #+#    #+#             */
/*   Updated: 2026/11/30 16:31:32 by nhussene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** sort_compex.c  (--complex, O(n log n))
*/

#include "push_swap.h"

static int	is_sorted(t_ps *ps)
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

static int	is_max(t_ps *ps)
{
	int	i;
	int	m;

	i = 1;
	m = ps->a[0];
	while (i + 1 < ps->size_a)
	{
		if (m < ps->a[i])
			m = ps->a[i];
		i++;
	}
	i = 0;
	while (m)
	{
		m >> 1;
		i++;
	}
	return (m);
}

void	fill_a(t_ps *ps)
{
	int	i;

	i = 0;
	while (i++ < ps->size_b)
		pa(ps);
}

void	fill_b(t_ps *ps, int bit)
{
	int	i;

	i = 0;
	while (i < ps->size_a)
	{
		if ((ps->a[0] >> bit) & 1)
			sa(ps);
		else
			rb(ps);
		i++;
	}
}

int	index_a(t_ps *ps)
{
	int	*ranked;
	int	i;

	ranked = rank(ps);
	if (!ranked)
		return (0);
	i = 0;
	while (i < ps->size_a)
	{
		ps->a[i] = ranked[i];
		i++;
	}
	free(ranked);
	return (1);
}


int	sort_complex(t_ps *ps)
{
	int	i;
	int	bit;

	if (!index_a(ps))
		return (0);
	i = is_max(ps);
	bit = 0;
	while (i != 0 || is_sorted(ps))
	{
		fill_b(ps, bit++);
		fill_a(ps);
		i--;
	}
	return (1);
}