/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_complex.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nhussene <nhussene@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 13:37:02 by nhussene          #+#    #+#             */
/*   Updated: 2026/12/02 12:45:10 by nhussene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** sort_compex.c  (--complex, O(n log n))
*/

#include "push_swap.h"
#include <stdio.h>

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
		m = m >> 1;
		i++;
	}
	return (i);
}

static void	fill_a(t_ps *ps)
{
	while (ps->size_b)
		pa(ps);
}

static void	fill_b(t_ps *ps, int bit, int size)
{
	int	i;

	i = 0;
	while (i < size)
	{
		if ((ps->a[0] >> bit) & 1)
			ra(ps);
		else
			pb(ps);
		i++;
	}
}

int	sort_complex(t_ps *ps)
{
	int	i;
	int	bit;

	if (!index_a(ps))
		return (0);
	i = is_max(ps);
	bit = 0;
	while (i != 0 || !is_sorted(ps))
	{
		fill_b(ps, bit++, ps->size_a);
		fill_a(ps);
		i--;
	}
	set_sign(ps, STRAT_COMPLEX);
	return (1);
}
