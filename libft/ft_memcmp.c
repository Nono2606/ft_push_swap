/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memcmp.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vsimonpi <vsimonpi@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/10 18:19:33 by vsimonpi          #+#    #+#             */
/*   Updated: 2026/11/15 10:31:44 by vsimonpi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_memcmp(const void *s1, const void *s2, size_t n)
{
	const unsigned char	*p1;
	const unsigned char	*p2;
	size_t				i;

	p1 = (const unsigned char *)s1;
	p2 = (const unsigned char *)s2;
	i = 0;
	while (i < n)
	{
		if (p1[i] != p2[i])
			return (p1[i] - p2[i]);
		i++;
	}
	return (0);
}
/*
int	main(void)
{
	int	a[2] = {256, 1};
	int	b[2] = {256, 2};

	printf("%d\n", ft_memcmp("bonjour", "bonsoir", 3));
	printf("%d\n", ft_memcmp("bonjour", "bonsoir", 5));
	printf("%d\n", ft_memcmp("ab\0x", "ab\0y", 4));
	printf("%d\n", ft_memcmp(a, b, sizeof(a)));
	return (0);
}
*/