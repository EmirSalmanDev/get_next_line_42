/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: esalman <esalman@student.42istanbul.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/04 15:15:07 by esalman           #+#    #+#             */
/*   Updated: 2026/02/09 19:44:46 by esalman          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static int	read_append(int fd, char **stash, char *buffer)
{
	int		bytes_read;
	char	*tmp;

	bytes_read = read(fd, buffer, BUFFER_SIZE);
	if (bytes_read == -1)
		return (bytes_read);
	buffer[bytes_read] = '\0';
	tmp = ft_strjoin(*stash, buffer);
	if (!tmp)
	{
		free(*stash);
		*stash = NULL;
		return (-1);
	}
	free(*stash);
	*stash = tmp;
	return (bytes_read);
}

static char	*init_buffer_and_stash(char **buffer, char *static_stash)
{
	*buffer = malloc(sizeof(char) * (BUFFER_SIZE + 1));
	if (!*buffer)
	{
		free(static_stash);
		return (NULL);
	}
	if (!static_stash)
		static_stash = ft_strdup("");
	if (!static_stash)
	{
		free(*buffer);
		return (NULL);
	}
	return (static_stash);
}

static char	*fill_stash_until_n(int fd, char *static_stash)
{
	char	*buffer;
	int		bytes_read;

	static_stash = init_buffer_and_stash(&buffer, static_stash);
	if (!static_stash)
		return (NULL);
	bytes_read = 1;
	while (!ft_strchr(static_stash, '\n') && bytes_read != 0)
	{
		bytes_read = read_append(fd, &static_stash, buffer);
		if (bytes_read == -1)
		{
			free(buffer);
			free(static_stash);
			return (NULL);
		}
	}
	free(buffer);
	return (static_stash);
}

static char	*split_stash_and_line(char **static_stash)
{
	char	*line;
	char	*temp_stash;
	int		i;
	int		len;

	if (!*static_stash || **static_stash == '\0')
		return (NULL);
	i = 0;
	while ((*static_stash)[i] && (*static_stash)[i] != '\n')
		i++;
	line = ft_substr(*static_stash, 0, i + ((*static_stash)[i] == '\n'));
	temp_stash = *static_stash;
	len = ft_strlen(temp_stash);
	if ((*static_stash)[i] == '\n')
		*static_stash = ft_substr(temp_stash, i + 1, len - (i + 1));
	else
		*static_stash = ft_substr(temp_stash, i, len - i);
	free(temp_stash);
	if (!*static_stash || **static_stash == '\0')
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
	if (!line && static_stash)
	{
		free(static_stash);
		static_stash = NULL;
	}
	return (line);
}
