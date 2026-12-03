/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_small.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nhussene <nhussene@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 13:26:22 by nhussene          #+#    #+#             */
/*   Updated: 2026/12/03 14:10:06 by nhussene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** sort_small.c
** A faire : gerer les cas simples avec le minimum d'operations.
*/

#include "push_swap.h"

static void	sort_three(t_ps *ps)
{
	int	biggest;
	int	i;

	i = 1;
	biggest = ps->a[0];
	while (i < ps->size_a)
	{
		if (biggest < ps->a[i])
			biggest = ps->a[i];
		i++;
	}
	if (ps->a[0] == biggest)
		ra(ps);
	else if (ps->a[1] == biggest)
		rra(ps);
	if (ps->a[0] > ps->a[1])
		sa(ps);
}

static void	sort_five(t_ps *ps)
{
	int	size;

	size = ps->size_a;
	while (size--)
	{
		if (ps->a[0] == 0 || ps->a[0] == 1)
			pb(ps);
		else
			ra(ps);
	}
	sort_three(ps);
	pa(ps);
	pa(ps);
	if (ps->a[0] > ps->a[1])
		sa(ps);
}

int	is_small_sort(t_ps *ps)
{
	if (ps->size_a == 3)
		return (sort_three(ps), 1);
	else if (ps->size_a == 5)
		return (sort_five(ps), 1);
	return (0);
}
