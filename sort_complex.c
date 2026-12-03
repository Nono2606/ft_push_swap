/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_complex.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nhussene <nhussene@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 13:37:02 by nhussene          #+#    #+#             */
/*   Updated: 2026/12/03 15:03:44 by nhussene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** sort_compex.c  (--complex, O(n log n))
*/

#include "push_swap.h"

static int	max_bits(int nbr)
{
	int	bits;

	bits = 0;
	while (nbr > 0)
	{
		nbr = nbr >> 1;
		bits++;
	}
	return (bits);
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
	int	a_bits;

	if (is_small_sort(ps))
		return (1);
	i = 0;
	a_bits = max_bits(ps->size_a - 1);
	while (i < a_bits)
	{
		fill_b(ps, i, ps->size_a);
		while (ps->size_b)
			pa(ps);
		if (is_sorted(ps))
			break ;
		i++;
	}
	return (1);
}
