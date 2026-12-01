/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nhussene <nhussene@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 07:58:25 by vsimonpi          #+#    #+#             */
/*   Updated: 2026/12/01 11:21:51 by nhussene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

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
		ps.strat = STRAT_ADAPTIVE;
	build_stack(&ps, argc, argv, start);
	print_stack("a : ", ps.a, ps.size_a);
	free_all(&ps);
	return (0);
}
