/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vsimonpi <vsimonpi@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/11 14:16:43 by vsimonpi          #+#    #+#             */
/*   Updated: 2026/11/15 10:06:11 by vsimonpi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static size_t	count_words(char const *s, char c)
{
	size_t	count;

	count = 0;
	while (*s)
	{
		while (*s && *s == c)
			s++;
		if (*s && *s != c)
		{
			count++;
			while (*s && *s != c)
				s++;
		}
	}
	return (count);
}

static char	*make_word(char const *s, size_t start, size_t end)
{
	char	*word;
	size_t	i;

	word = malloc(end - start + 1);
	if (!word)
		return (NULL);
	i = 0;
	while (start < end)
		word[i++] = s[start++];
	word[i] = '\0';
	return (word);
}

static void	free_tab(char **tab, size_t count)
{
	size_t	i;

	i = 0;
	while (i < count)
	{
		free(tab[i]);
		i++;
	}
	free(tab);
}

static char	**fill_tab(char **tab, char const *s, char c)
{
	size_t	i;
	size_t	start;
	size_t	word;

	{
		i = 0;
		word = 0;
		while (s[i])
		{
			while (s[i] && s[i] == c)
				i++;
			start = i;
			while (s[i] && s[i] != c)
				i++;
			if (i > start)
			{
				tab[word] = make_word(s, start, i);
				if (!tab[word])
					return (free_tab(tab, word), NULL);
				word++;
			}
		}
		tab[word] = NULL;
		return (tab);
	}
}

char	**ft_split(char const *s, char c)
{
	char	**tab;
	size_t	word;

	word = count_words(s, c);
	tab = malloc(sizeof(char *) * (word + 1));
	if (!tab)
		return (NULL);
	tab = fill_tab(tab, s, c);
	return (tab);
}
/*
	int main(void)
{
	char	**tab;
	int		i;

	tab = ft_split("Bonjour tout le monde", ' ');
	if (!tab)
		return (1);
	i = 0;
	printf("Contenu du tableau :\n");
	while (tab[i])
	{
		printf("tab[%d] = %s\n", i, tab[i]);
		i++;
	}
	// Libération de la mémoire
	i = 0;
	while (tab[i])
	{
		free(tab[i]);
		i++;
	}
	free(tab);
	return (0);
}
*/