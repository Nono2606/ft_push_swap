/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_simple.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nhussene <nhussene@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 13:37:18 by nhussene          #+#    #+#             */
/*   Updated: 2026/12/03 13:31:06 by nhussene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** sort_simple.c  (--simple, O(n^2))
*/

#include "push_swap.h"

static int	get_min(t_ps *ps)
{
	int	i;
	int	m;

	i = 0;
	m = ps->a[i++];
	while (i < ps->size_a)
	{
		if (m > ps->a[i])
			m = ps->a[i];
		i++;
	}
	return (m);
}

int	sort_simple(t_ps *ps)
{
	int	*pta;
	int	smallest_nbr;

	if (is_small_sort(ps))
		return (1);
	pta = (*ps).a;
	while (!is_sorted(ps))
	{
		smallest_nbr = get_min(ps);
		if (pta[0] == smallest_nbr)
			pb(ps);
		else if (find_pos(pta, ps->size_a, smallest_nbr) <= ps->size_a / 2)
			ra(ps);
		else
			rra(ps);
	}
	while (ps->size_b)
		pa(ps);
	return (1);
}
