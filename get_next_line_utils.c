/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: esalman <esalman@student.42istanbul.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/04 15:04:07 by esalman           #+#    #+#             */
/*   Updated: 2026/02/04 16:45:06 by esalman          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*ft_strjoin(char const *s1, char const *s2)
{
	char	*join;
	size_t	i;
	size_t	j;

	j = 0;
	i = 0;
	if (!s1 || !s2)
		return (NULL);
	join = malloc(ft_strlen(s1) + ft_strlen(s2) + 1);
	if (!join)
		return (NULL);
	while (s1[i])
	{
		join[i] = s1[i];
		i++;
	}
	while (s2[j])
	{
		join[i + j] = s2[j];
		j++;
	}
	join[i + j] = '\0';
	return (join);
}

size_t	ft_strlen(const char *s)
{
	size_t	i;

	i = 0;
	if (!s)
		return (0);
	while (s[i] != '\0')
		i++;
	return (i);
}

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	char	*sub;
	size_t	i;

	if (!s)
		return (NULL);
	sub = (char *)malloc(len + 1);
	if (!sub)
		return (NULL);
	i = 0;
	while (i < len)
	{
		sub[i] = s[start + i];
		i++;
	}
	sub[i] = '\0';
	return (sub);
}

char	*ft_strdup(const char *s1)
{
	int		length;
	int		i;
	char	*loc;

	i = 0;
	length = ft_strlen(s1) + 1;
	loc = malloc(1 * length);
	if (!loc)
		return (0);
	while (s1[i] != '\0')
	{
		loc[i] = s1[i];
		i++;
	}
	loc[i] = '\0';
	return (loc);
}

char	*ft_strchr(const char *s, int c)
{
	int				i;
	unsigned char	casted_c;

	casted_c = (unsigned char)c;
	i = 0;
	while (s[i] != '\0')
	{
		if (casted_c == s[i])
			return ((char *)&s[i]);
		i++;
	}
	if (casted_c == s[i])
		return ((char *)&s[i]);
	return (0);
}
