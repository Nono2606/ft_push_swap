/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstnew.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vsimonpi <vsimonpi@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/11 14:56:58 by vsimonpi          #+#    #+#             */
/*   Updated: 2026/11/12 17:38:16 by vsimonpi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

t_list	*ft_lstnew(void *content)
{
	t_list	*new_node;

	new_node = malloc(sizeof(t_list));
	if (!new_node)
		return (NULL);
	new_node->content = content;
	new_node->next = NULL;
	return (new_node);
}
/*
int	main(void)
{
	char	*str;
	t_list	*node;

	str = "Bonjour";
	node = ft_lstnew(str);
	if (!node)
		return (1);
	printf("Content : %s\n", (char *)node->content);
	printf("Next : %p\n", (void *)node->next);
	free(node);
	return (0);
}
*/