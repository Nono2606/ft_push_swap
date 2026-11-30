/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rev_rotate.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vsimonpi <vsimonpi@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 08:02:40 by vsimonpi          #+#    #+#             */
/*   Updated: 2026/11/30 08:02:41 by vsimonpi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	rev_rotate(int *s, int size)
{
	int	tmp;
	int	i;

	if (size < 2)
		return ;
	tmp = s[size - 1];
	i = size - 1;
	while (i > 0)
	{
		s[i] = s[i - 1];
		i--;
	}
	s[0] = tmp;
}

void	rra(t_ps *ps)
{
	rev_rotate(ps->a, ps->size_a);
	ps->ops[OP_RRA]++;
	ft_printf("rra\n");
}

void	rrb(t_ps *ps)
{
	rev_rotate(ps->b, ps->size_b);
	ps->ops[OP_RRB]++;
	ft_printf("rrb\n");
}

void	rrr(t_ps *ps)
{
	rev_rotate(ps->a, ps->size_a);
	rev_rotate(ps->b, ps->size_b);
	ps->ops[OP_RRR]++;
	ft_printf("rrr\n");
}
