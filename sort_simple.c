/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_simple.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nhussene <nhussene@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 13:37:18 by nhussene          #+#    #+#             */
/*   Updated: 2026/11/30 13:37:28 by nhussene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** sort_simple.c  (--simple, O(n^2))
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

static int	is_minus(t_ps *ps, int nb)
{
	int	i;

	i = 0;
	while (i + 1 < ps->size_a)
	{
		if (nb > ps->a[i + 1])
			return (0);
		i++;
	}
	return (1);
}

int	sort_simple(t_ps *ps)
{
	int	*pta;
	int	i;

	if (!ps)
		return (0);
	pta = (*ps).a;
	while (!is_sorted(ps))
	{
		if (is_minus(ps, pta[0]))
			pb(ps);
		if (pta[0] > pta[1])
			sa(ps);
		else
			ra(ps);
	}
	i = 0;
	if (ps->size_b > 0)
	{
		while (i + 1 < ps->size_b)
		{
			pa(ps);
			i++;
		}
	}
	return (1);
}
