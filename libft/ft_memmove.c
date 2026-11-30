/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memmove.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vsimonpi <vsimonpi@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/10 17:20:06 by vsimonpi          #+#    #+#             */
/*   Updated: 2026/11/12 14:44:42 by vsimonpi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memmove(void *dest, const void *src, size_t n)
{
	unsigned char		*d;
	const unsigned char	*s;

	if (!dest && !src)
		return (NULL);
	d = (unsigned char *)dest;
	s = (const unsigned char *)src;
	if (d < s)
		return (ft_memcpy(dest, src, n));
	while (n > 0)
	{
		n--;
		d[n] = s[n];
	}
	return (dest);
}
/*

int	main(void)
{
	char	a[] = "abcdef";
	char	b[] = "abcdef";

	ft_memmove(a + 2, a, 3);
	printf("%s\n", a);
	ft_memmove(b, b + 2, 3);
	printf("%s\n", b);
	return (0);
}
	*/