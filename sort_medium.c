/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_medium.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nhussene <nhussene@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 12:04:57 by vsimonpi          #+#    #+#             */
/*   Updated: 2026/12/01 13:52:01 by nhussene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	chunk_size(int n)
{
	int	c;

	c = 1;
	while (c * c < n)
		c++;
	return (c * 2);
}

static void	push_chunks(t_ps *ps)
{
	int	chunk;
	int	limit;

	chunk = chunk_size(ps->nb_elems);
	limit = chunk;
	while (ps->size_a > 0)
	{
		if (ps->a[0] < limit)
		{
			pb(ps);
			if (ps->b[0] < limit - chunk / 2)
				rb(ps);
			if (ps->size_b >= limit)
				limit += chunk;
		}
		else
			ra(ps);
	}
}

static int	find_pos(int *s, int size, int value)
{
	int	i;

	i = 0;
	while (i < size && s[i] != value)
		i++;
	return (i);
}

static void	bring_back(t_ps *ps)
{
	int	pos;

	while (ps->size_b > 0)
	{
		pos = find_pos(ps->b, ps->size_b, ps->size_b - 1);
		if (pos <= ps->size_b / 2)
			while (ps->b[0] != ps->size_b - 1)
				rb(ps);
		else
			while (ps->b[0] != ps->size_b - 1)
				rrb(ps);
		pa(ps);
	}
}

int	sort_medium(t_ps *ps)
{
	push_chunks(ps);
	bring_back(ps);
	set_sign(ps, STRAT_MEDIUM);
	return (1);
}
