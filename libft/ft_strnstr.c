/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strnstr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vsimonpi <vsimonpi@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/10 18:28:04 by vsimonpi          #+#    #+#             */
/*   Updated: 2026/11/10 18:36:26 by vsimonpi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strnstr(const char *big, const char *little, size_t len)
{
	size_t	i;
	size_t	little_len;

	if (!*little)
		return ((char *)big);
	little_len = ft_strlen(little);
	i = 0;
	while (big[i] && i < len)
	{
		if (little_len <= len - i && ft_strncmp(big + i, little,
				little_len) == 0)
			return ((char *)(big + i));
		i++;
	}
	return (NULL);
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
	r = ft_strnstr("bonjour", "", 3);
	printf("%s\n", r ? r : "NULL");
	return (0);
}
*/