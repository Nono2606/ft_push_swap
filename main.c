/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vsimonpi <vsimonpi@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 07:58:25 by vsimonpi          #+#    #+#             */
/*   Updated: 2026/12/02 13:02:58 by vsimonpi         ###   ########.fr       */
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

static int	selected_sort(t_ps *ps)
{
	if (ps->strat == STRAT_SIMPLE)
		return (sort_simple(ps));
	else if (ps->strat == STRAT_MEDIUM)
		return (sort_medium(ps));
	else if (ps->strat == STRAT_COMPLEX)
		return (sort_complex(ps));
	else if (ps->strat == STRAT_ADAPTIVE)
		return (sort_custom(ps));
	else
		return (-1);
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
