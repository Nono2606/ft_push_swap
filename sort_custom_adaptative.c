/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_custom_adaptative.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nhussene <nhussene@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 09:24:09 by nhussene          #+#    #+#             */
/*   Updated: 2026/12/01 11:23:12 by nhussene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	sort_selector(t_ps *ps)
{
	if (disorder_below(ps, 20))
		return (STRAT_SIMPLE);
	if (disorder_below(ps, 50))
		return (STRAT_MEDIUM);
	else
		return (STRAT_COMPLEX);
	return (-1);
}

int	sort_custom(t_ps *ps)
{
	int	s;

	s = sort_selector(ps);
	if (!s)
	{
		error_exit(ps);
		return (0);
	}
	ps->sign = s;
	if (s == 1)
		return (sort_simple(ps));
	else if (s == 2)
		return (0/*sort_medium(ps)*/); // remove comment when medium is made
	else 
		return (sort_complex(ps));
	return (-1);
}
