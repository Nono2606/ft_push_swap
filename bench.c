/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nhussene <nhussene@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 12:35:29 by vsimonpi          #+#    #+#             */
/*   Updated: 2026/12/03 09:27:20 by nhussene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	print_disorder(t_ps *ps)
{
	long	pct;

	pct = 0;
	if (ps->pairs > 0)
		pct = ps->inversions * 10000 / ps->pairs;
	ft_putstr_fd("[bench] disorder:  ", 2);
	ft_putnbr_fd((int)(pct / 100), 2);
	ft_putstr_fd(".", 2);
	if (pct % 100 < 10)
		ft_putstr_fd("0", 2);
	ft_putnbr_fd((int)(pct % 100), 2);
	ft_putstr_fd("%\n", 2);
}

static void	print_strategy(t_ps *ps)
{
	ft_putstr_fd("[bench] strategy:  ", 2);
	if (ps->strat == STRAT_SIMPLE)
		ft_putstr_fd("Simple", 2);
	else if (ps->strat == STRAT_MEDIUM)
		ft_putstr_fd("Medium", 2);
	else if (ps->strat == STRAT_COMPLEX)
		ft_putstr_fd("Complex", 2);
	else
		ft_putstr_fd("Adaptive", 2);
	if (ps->sign == STRAT_SIMPLE)
		ft_putstr_fd(" / O(n²)\n", 2);
	else if (ps->sign == STRAT_MEDIUM)
		ft_putstr_fd(" / O(n√n)\n", 2);
	else
		ft_putstr_fd(" / O(n log n)\n", 2);
}

static void	print_count(char *name, int value, char *end)
{
	ft_putstr_fd(name, 2);
	ft_putstr_fd(":  ", 2);
	ft_putnbr_fd(value, 2);
	ft_putstr_fd(end, 2);
}

static int	total_ops(t_ps *ps)
{
	int	total;
	int	i;

	total = 0;
	i = 0;
	while (i < OP_COUNT)
	{
		total += ps->ops[i];
		i++;
	}
	return (total);
}

void	print_bench(t_ps *ps)
{
	print_disorder(ps);
	print_strategy(ps);
	print_count("[bench] total_ops", total_ops(ps), "\n");
	print_count("[bench] sa", ps->ops[OP_SA], "  ");
	print_count("sb", ps->ops[OP_SB], "  ");
	print_count("ss", ps->ops[OP_SS], "  ");
	print_count("pa", ps->ops[OP_PA], "  ");
	print_count("pb", ps->ops[OP_PB], "\n");
	print_count("[bench] ra", ps->ops[OP_RA], "  ");
	print_count("rb", ps->ops[OP_RB], "  ");
	print_count("rr", ps->ops[OP_RR], "  ");
	print_count("rra", ps->ops[OP_RRA], "  ");
	print_count("rrb", ps->ops[OP_RRB], "  ");
	print_count("rrr", ps->ops[OP_RRR], "\n");
}
