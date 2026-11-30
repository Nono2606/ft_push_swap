/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vsimonpi <vsimonpi@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 08:01:24 by vsimonpi          #+#    #+#             */
/*   Updated: 2026/11/30 08:01:25 by vsimonpi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	rotate(int *s, int size)
{
	int	tmp;
	int	i;

	if (size < 2)
		return ;
	tmp = s[0];
	i = 0;
	while (i < size - 1)
	{
		s[i] = s[i + 1];
		i++;
	}
	s[size - 1] = tmp;
}

void	ra(t_ps *ps)
{
	rotate(ps->a, ps->size_a);
	ps->ops[OP_RA]++;
	ft_printf("ra\n");
}

void	rb(t_ps *ps)
{
	rotate(ps->b, ps->size_b);
	ps->ops[OP_RB]++;
	ft_printf("rb\n");
}

void	rr(t_ps *ps)
{
	rotate(ps->a, ps->size_a);
	rotate(ps->b, ps->size_b);
	ps->ops[OP_RR]++;
	ft_printf("rr\n");
}