/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   disorder.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vsimonpi <vsimonpi@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 11:50:57 by vsimonpi          #+#    #+#             */
/*   Updated: 2026/11/30 12:26:44 by vsimonpi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	compute_disorder(t_ps *ps)
{
	int	i;
	int	j;

	ps->inversions = 0;
	ps->pairs = 0;
	i = 0;
	while (i < ps->size_a)
	{
		j = i + 1;
		while (j < ps->size_a)
		{
			if (ps->a[i] > ps->a[j])
				ps->inversions++;
			ps->pairs++;
			j++;
		}
		i++;
	}
}

int	disorder_below(t_ps *ps, int percent)
{
	if (ps->pairs == 0)
		return (0 < percent);
	return (ps->inversions * 100 < (long)percent * ps->pairs);
}
