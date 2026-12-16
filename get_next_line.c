/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hamkaddo <hamkaddo@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 18:55:38 by hamkaddo          #+#    #+#             */
/*   Updated: 2026/12/15 13:43:57 by hamkaddo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*free_left_over_set_null(char **left_over)
{
	free(*left_over);
	*left_over = NULL;
	return (NULL);
}

static int	read_chunk(int fd, char *buffer, char **left_over)
{
	ssize_t	n;

	n = read(fd, buffer, BUFFER_SIZE);
	if (n <= 0)
		return ((int) n);
	buffer[n] = '\0';
	*left_over = ft_strjoin(*left_over, buffer);
	if (!*left_over)
		return (-1);
	return (1);
}

static int	read_and_left_over(int fd, char **left_over)
{
	char	*buffer;
	int		status;

	buffer = malloc(((size_t) BUFFER_SIZE + 1) * sizeof(char));
	if (!buffer)
		return (-1);
	status = 1;
	while (status > 0 && (!*left_over || !has_newline(*left_over)))
		status = read_chunk(fd, buffer, left_over);
	free(buffer);
	return (status);
}

static char	*extract_line(char **left_over)
{
	char	*line;
	char	*tmp;

	line = get_line(*left_over);
	if (!line)
		return (free_left_over_set_null(left_over));
	tmp = update_left_over(*left_over);
	if (!tmp)
	{
		free(line);
		return (free_left_over_set_null(left_over));
	}
	free_left_over_set_null(left_over);
	if (!*tmp)
	{
		free(tmp);
		return (line);
	}
	*left_over = tmp;
	return (line);
}

char	*get_next_line(int fd)
{
	static char	*left_over;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	if (read_and_left_over(fd, &left_over) < 0)
		return (free_left_over_set_null(&left_over));
	if (!left_over)
		return (NULL);
	return (extract_line(&left_over));
}
