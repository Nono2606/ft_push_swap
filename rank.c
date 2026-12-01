/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rank.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nhussene <nhussene@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 13:52:36 by nhussene          #+#    #+#             */
/*   Updated: 2026/12/01 13:52:42 by nhussene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** rank.c
** A faire : remplacer chaque nombre de a par son rang (0 = le plus
** petit, nb_elems - 1 = le plus grand), juste apres compute_disorder.
** Ex : -5 42 7 -> 0 2 1. L'ordre reste le meme, donc les operations
** qui trient les rangs trient aussi les vrais nombres.
*/

#include "push_swap.h"

static int	high(int *a, int nb, int size)
{
	int	i;
	int	result;

	i = 0;
	result = 0;
	while (i < size)
	{
		if (a[i] < nb)
			result++;
		i++;
	}
	return (result);
}

int	*rank(t_ps *ps)
{
	int	*ranked;
	int	*pa;
	int	i;
	int	size;

	if (!ps)
		return (NULL);
	size = (*ps).size_a;
	ranked = malloc(size * sizeof(int));
	if (!ranked)
		return (NULL);
	i = 0;
	pa = (*ps).a;
	while (i < size)
	{
		ranked[i] = high(pa, pa[i], size);
		i++;
	}
	return (ranked);
}
