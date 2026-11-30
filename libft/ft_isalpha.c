/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_isalpha.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vsimonpi <vsimonpi@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/10 14:48:13 by vsimonpi          #+#    #+#             */
/*   Updated: 2026/11/10 16:08:13 by vsimonpi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_isalpha(int c)
{
	if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'))
		return (1);
	return (0);
}
/*
int	main(void)
{
	printf("'a'  : %d \n", ft_isalpha('a'));
	printf("'Z'  : %d \n", ft_isalpha('Z'));
	printf("'Z'  : %d \n", ft_isalpha('9'));
	printf("68  : %d ", ft_isalpha(68));
	return (0);
}
*/