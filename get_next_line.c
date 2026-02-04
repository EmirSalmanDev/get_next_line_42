/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: esalman <esalman@student.42istanbul.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/04 15:15:07 by esalman           #+#    #+#             */
/*   Updated: 2026/02/04 16:46:34 by esalman          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*fill_stash_until_n(int fd, char *static_stash)
{
	char	buffer[BUFFER_SIZE + 1];
	int		bytes_read;
	char	*temp;

	// ft_strchr patlıyo
	if (!static_stash)
		static_stash = ft_strdup("");
	bytes_read = 1;
	while (!ft_strchr(static_stash, '\n') && bytes_read != 0)
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read == -1)
		{
			free(static_stash);
			return (NULL);
		}
		buffer[bytes_read] = '\0';
		temp = static_stash;
		static_stash = ft_strjoin(temp, buffer);
		free(temp);
	}
	return (static_stash);
}

static char	*split_stash_and_line(char **static_stash)
{
	char	*line;
	char	*temp_stash;
	int		i;

	i = 0;
	while ((*static_stash)[i] && (*static_stash)[i] != '\n')
		i++;
	line = ft_substr(*static_stash, 0, i + ((*static_stash)[i] == '\n'));
	temp_stash = *static_stash;
	*static_stash = ft_substr(temp_stash, i + (temp_stash[i] == '\n'),
			ft_strlen(temp_stash));
	free(temp_stash);
	if (*static_stash && **static_stash == '\0') // EOF
	{
		free(*static_stash);
		*static_stash = NULL;
	}
	return (line);
}

char	*get_next_line(int fd)
{
	static char	*static_stash = NULL;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	static_stash = fill_stash_until_n(fd, static_stash);
	if (!static_stash)
		return (NULL);
	line = split_stash_and_line(&static_stash);
	return (line);
}
