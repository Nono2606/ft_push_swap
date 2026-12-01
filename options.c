/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   options.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nhussene <nhussene@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 08:03:45 by vsimonpi          #+#    #+#             */
/*   Updated: 2026/12/01 11:59:40 by nhussene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	get_strat(char *s)
{
	if (ft_strncmp(s, "--simple", 9) == 0)
		return (STRAT_SIMPLE);
	if (ft_strncmp(s, "--medium", 9) == 0)
		return (STRAT_MEDIUM);
	if (ft_strncmp(s, "--complex", 10) == 0)
		return (STRAT_COMPLEX);
	if (ft_strncmp(s, "--adaptive", 11) == 0)
		return (STRAT_ADAPTIVE);
	return (-1);
}

int	parse_options(t_ps *ps, int argc, char **argv)
{
	int	i;
	int	s;
	int	chosen;

	i = 1;
	chosen = 0;
	while (i < argc && ft_strncmp(argv[i], "--", 2) == 0)
	{
		s = get_strat(argv[i]);
		if (ft_strncmp(argv[i], "--bench", 8) == 0)
			ps->bench = 1;
		else if (s == -1 || (chosen && (int)ps->strat != s))
			error_exit(ps);
		else
		{
			ps->strat = s;
			chosen = 1;
		}
		i++;
	}
	if (!chosen && (i == 2 || i == 1))
		ps->strat = STRAT_ADAPTIVE;
	return (i);
}
