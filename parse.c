/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nhussene <nhussene@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 08:04:22 by vsimonpi          #+#    #+#             */
/*   Updated: 2026/12/01 11:15:09 by nhussene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	count_words(char *s)
{
	int	count;
	int	i;

	count = 0;
	i = 0;
	while (s[i])
	{
		if (s[i] != ' ' && (i == 0 || s[i - 1] == ' '))
			count++;
		i++;
	}
	return (count);
}

static int	count_numbers(t_ps *ps, int argc, char **argv, int start)
{
	int	total;
	int	words;

	total = 0;
	while (start < argc)
	{
		words = count_words(argv[start]);
		if (words == 0)
			error_exit(ps);
		total += words;
		start++;
	}
	return (total);
}

static void	fill_from_arg(t_ps *ps, char *arg)
{
	char	**words;
	int		j;
	int		n;

	words = ft_split(arg, ' ');
	if (!words)
		error_exit(ps);
	j = 0;
	while (words[j])
	{
		if (!str_to_int(words[j], &n) || is_duplicate(ps, n))
		{
			free_words(words);
			error_exit(ps);
		}
		ps->a[ps->size_a] = n;
		ps->size_a++;
		j++;
	}
	free_words(words);
}

void	build_stack(t_ps *ps, int argc, char **argv, int start)
{
	int	i;

	ps->nb_elems = count_numbers(ps, argc, argv, start);
	ps->a = malloc(sizeof(int) * ps->nb_elems);
	ps->b = malloc(sizeof(int) * ps->nb_elems);
	if (!ps->a || !ps->b)
		error_exit(ps);
	i = start;
	while (i < argc)
	{
		fill_from_arg(ps, argv[i]);
		i++;
	}
}
