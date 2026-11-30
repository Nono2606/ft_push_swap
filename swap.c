/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vsimonpi <vsimonpi@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 07:41:44 by vsimonpi          #+#    #+#             */
/*   Updated: 2026/11/30 07:41:45 by vsimonpi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	swap(int *s, int size)
{
	int	tmp;

	if (size < 2)
		return ;
	tmp = s[0];
	s[0] = s[1];
	s[1] = tmp;
}

void	sa(t_ps *ps)
{
	swap(ps->a, ps->size_a);
	ps->ops[OP_SA]++;
	ft_printf("sa\n");
}

void	sb(t_ps *ps)
{
	swap(ps->b, ps->size_b);
	ps->ops[OP_SB]++;
	ft_printf("sb\n");
}

void	ss(t_ps *ps)
{
	swap(ps->a, ps->size_a);
	swap(ps->b, ps->size_b);
	ps->ops[OP_SS]++;
	ft_printf("ss\n");
}