/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nhussene <nhussene@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 07:58:25 by vsimonpi          #+#    #+#             */
/*   Updated: 2026/12/03 13:29:09 by nhussene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	sort_selector(t_ps *ps)
{
	if (disorder_below(ps, 20))
		return (STRAT_SIMPLE);
	if (disorder_below(ps, 50))
		return (STRAT_MEDIUM);
	else
		return (STRAT_COMPLEX);
}

static void	apply_ranks(t_ps *ps)
{
	int	*ranked;
	int	i;

	ranked = rank(ps);
	if (!ranked)
		error_exit(ps);
	i = 0;
	while (i < ps->size_a)
	{
		ps->a[i] = ranked[i];
		i++;
	}
	free(ranked);
}

static void	sort_stack(t_ps *ps)
{
	if (ps->strat == STRAT_ADAPTIVE)
		set_sign(ps, sort_selector(ps));
	else
		set_sign(ps, ps->strat);
	if (is_sorted(ps))
		return ;
	if (ps->sign == STRAT_SIMPLE)
		sort_simple(ps);
	else if (ps->sign == STRAT_MEDIUM)
		sort_medium(ps);
	else
		sort_complex(ps);
}

int	main(int argc, char **argv)
{
	t_ps	ps;
	int		start;

	ft_bzero(&ps, sizeof(t_ps));
	if (argc < 2)
		return (0);
	start = parse_options(&ps, argc, argv);
	if (start == argc)
		return (0);
	build_stack(&ps, argc, argv, start);
	compute_disorder(&ps);
	apply_ranks(&ps);
	sort_stack(&ps);
	if (ps.bench)
		print_bench(&ps);
	free_all(&ps);
	return (0);
}
