/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstmap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vsimonpi <vsimonpi@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/11 17:11:53 by vsimonpi          #+#    #+#             */
/*   Updated: 2026/11/12 18:01:49 by vsimonpi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

t_list	*ft_lstmap(t_list *lst, void *(*f)(void *), void (*del)(void *))
{
	t_list	*new_lst;
	t_list	*new_node;

	if (!lst || !f)
		return (NULL);
	new_lst = NULL;
	while (lst)
	{
		new_node = ft_lstnew(f(lst->content));
		if (!new_node)
		{
			ft_lstclear(&new_lst, del);
			return (NULL);
		}
		ft_lstadd_back(&new_lst, new_node);
		lst = lst->next;
	}
	return (new_lst);
}
/*
void	*to_upper(void *content)
{
	char	*str;
	char	*new;
	size_t	i;

	str = (char *)content;
	new = malloc(ft_strlen(str) + 1);
	i = 0;
	if (!new)
		return (NULL);
	while (str[i])
	{
		new[i] = toupper((unsigned char)str[i]);
		i++;
	}
	new[i] = '\0';
	return (new);
}

void	del(void *content)
{
	free(content);
}

int	main(void)
{
	t_list	*lst;
	t_list	*new_lst;

	lst = ft_lstnew(ft_strdup("bonjour"));
	ft_lstadd_back(&lst, ft_lstnew(ft_strdup("vincent")));
	new_lst = ft_lstmap(lst, to_upper, del);
	while (new_lst)
	{
		printf("%s\n", (char *)new_lst->content);
		new_lst = new_lst->next;
	}
	ft_lstclear(&lst, del);
	ft_lstclear(&new_lst, del);
	return (0);
}
*/