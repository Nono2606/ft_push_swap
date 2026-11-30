/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memchr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vsimonpi <vsimonpi@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/10 18:15:47 by vsimonpi          #+#    #+#             */
/*   Updated: 2026/11/12 15:29:15 by vsimonpi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memchr(const void *s, int c, size_t n)
{
	const unsigned char	*ptr;
	size_t				i;

	ptr = (const unsigned char *)s;
	i = 0;
	while (i < n)
	{
		if (ptr[i] == (unsigned char)c)
			return ((void *)&ptr[i]);
		i++;
	}
	return (NULL);
}

/* int main(void)
{
	char	str[] = "Bonjour toi";
	char	*result;

	result = ft_memchr(str, 'o', 11);
	if (result)
		printf("Caractere trouve : %s\n", result);
	else
		printf("Caractere introuvable\n");
	result = ft_memchr(str, 'z', 11);
	if (result)
		printf("Caractere trouve : %s\n", result);
	else
		printf("Caractere introuvable\n");
	result = ft_memchr(str, 'o', 1);
	if (result)
		printf("Caractere trouve : %s\n", result);
	else
		printf("Caractere introuvable\n");
	return (0);
}
	*/