/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nhussene <nhussene@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 08:00:43 by vsimonpi          #+#    #+#             */
/*   Updated: 2026/12/01 13:54:06 by nhussene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	push(int *from, int *size_from, int *to, int *size_to)
{
	int	tmp;
	int	i;

	if (*size_from == 0)
		return ;
	tmp = from[0];
	i = 0;
	while (i < *size_from - 1)
	{
		from[i] = from[i + 1];
		i++;
	}
	i = *size_to;
	while (i > 0)
	{
		to[i] = to[i - 1];
		i--;
	}
	to[0] = tmp;
	(*size_from)--;
	(*size_to)++;
}

void	pa(t_ps *ps)
{
	push(ps->b, &ps->size_b, ps->a, &ps->size_a);
	ps->ops[OP_PA]++;
	ft_printf("pa\n");
}

void	pb(t_ps *ps)
{
	push(ps->a, &ps->size_a, ps->b, &ps->size_b);
	ps->ops[OP_PB]++;
	ft_printf("pb\n");
}
