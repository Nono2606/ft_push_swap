/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_complex.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nhussene <nhussene@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 13:37:02 by nhussene          #+#    #+#             */
/*   Updated: 2026/11/30 15:59:38 by nhussene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** sort_compex.c  (--complex, O(n log n))
*/

#include "push_swap.h"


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

void	fill_b(t_ps *ps)
{
	int	i;

	i = 0;
	while (i + 1 < ps->size_a)
	{
		if (ps->a[0] & 1)
			pb(ps);
		else
		{
			sa(ps);
			i++;
		}
	}
}


int	sort_complex(t_ps *ps)
{
	int	i;

	i = is_max(ps);
	while (i != 0)
	{
		fill_b(ps);
		fill_a(ps);
		i--;
	}
}