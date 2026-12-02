/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nhussene <nhussene@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 07:58:25 by vsimonpi          #+#    #+#             */
/*   Updated: 2026/12/02 11:44:30 by nhussene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
/*
static void	print_stack(char *name, int *s, int size)
{
	int	i;

	ft_putstr_fd(name, 2);
	i = 0;
	while (i < size)
	{
		ft_putnbr_fd(s[i], 2);
		ft_putstr_fd(" ", 2);
		i++;
	}
	ft_putstr_fd("\n", 2);
	//print_stack("a : ", ps.a, ps.size_a);
}*/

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
	selected_sort(&ps);
	free_all(&ps);
	return (0);
}
