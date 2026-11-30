/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strncmp.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vsimonpi <vsimonpi@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/10 18:10:11 by vsimonpi          #+#    #+#             */
/*   Updated: 2026/11/12 15:40:33 by vsimonpi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_strncmp(const char *s1, const char *s2, size_t n)
{
	size_t	i;

	i = 0;
	while (i < n && s1[i] && s1[i] == s2[i])
		i++;
	if (i == n)
		return (0);
	return ((unsigned char)s1[i] - (unsigned char)s2[i]);
}
/*
int	main(void)
{
	char	*r;

	r = ft_strnstr("bonjour", "bon", 3);
	printf("%s\n", r ? r : "NULL");
	r = ft_strnstr("bonjour", "jour", 7);
	printf("%s\n", r ? r : "NULL");
	r = ft_strnstr("bonjour", "jour", 5);
	printf("%s\n", r ? r : "NULL");
	return (0);
}
*/