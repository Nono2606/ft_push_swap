/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strchr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vsimonpi <vsimonpi@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/10 18:08:04 by vsimonpi          #+#    #+#             */
/*   Updated: 2026/11/19 17:03:52 by vsimonpi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strchr(const char *s, int c)
{
	while (*s)
	{
		if (*s == (char)c)
			return ((char *)s);
		s++;
	}
	if ((char)c == '\0')
		return ((char *)s);
	return (NULL);
}
/*
int	main(void)
{
	char	*str;
	char	*result;

	
	str = "Bonjour";
	result = ft_strchr(str, 'j');
	if (result)
		printf("Trouve : %s\n", result);
	else
		printf("Pas trouve\n");
	return (0);
}
*/