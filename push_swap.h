/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nhussene <nhussene@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 07:42:51 by vsimonpi          #+#    #+#             */
/*   Updated: 2026/12/03 13:25:48 by nhussene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdlib.h>
# include <unistd.h>
# include "libft.h"
# include "ft_printf.h"
# include <limits.h>

typedef enum e_op
{
	OP_SA,
	OP_SB,
	OP_SS,
	OP_PA,
	OP_PB,
	OP_RA,
	OP_RB,
	OP_RR,
	OP_RRA,
	OP_RRB,
	OP_RRR,
	OP_COUNT
}	t_op;

typedef enum e_strat
{
	STRAT_ADAPTIVE,
	STRAT_SIMPLE,
	STRAT_MEDIUM,
	STRAT_COMPLEX
}	t_strat;

/* sommet de la pile = case 0 (a[0] et b[0]) */
typedef struct s_ps
{
	int		*a;
	int		*b;
	int		size_a;
	int		size_b;
	int		nb_elems;
	int		ops[OP_COUNT];
	t_strat	strat;
	t_strat	sign;
	int		bench;
	long	inversions;
	long	pairs;
}	t_ps;

void	sa(t_ps *ps);
void	sb(t_ps *ps);
void	ss(t_ps *ps);
void	pa(t_ps *ps);
void	pb(t_ps *ps);
void	ra(t_ps *ps);
void	rb(t_ps *ps);
void	rr(t_ps *ps);
void	rra(t_ps *ps);
void	rrb(t_ps *ps);
void	rrr(t_ps *ps);

void	free_all(t_ps *ps);
void	error_exit(t_ps *ps);
void	free_words(char **words);
int		parse_options(t_ps *ps, int argc, char **argv);
void	build_stack(t_ps *ps, int argc, char **argv, int start);
int		str_to_int(char *s, int *out);
int		is_duplicate(t_ps *ps, int n);
void	compute_disorder(t_ps *ps);
int		disorder_below(t_ps *ps, int percent);
int		sort_simple(t_ps *ps);
int		sort_complex(t_ps *ps);
int		sort_medium(t_ps *ps);
int		*rank(t_ps *ps);
int		is_sorted(t_ps *ps);
void	set_sign(t_ps *ps, int strat);
int		index_a(t_ps *ps);
void	print_bench(t_ps *ps);
int		find_pos(int *s, int size, int value);
int		is_small_sort(t_ps *ps);

#endif