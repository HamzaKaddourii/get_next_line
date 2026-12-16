/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hamkaddo <hamkaddo@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 18:55:21 by hamkaddo          #+#    #+#             */
/*   Updated: 2026/12/16 15:13:03 by hamkaddo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	ft_strlen(const char *s)
{
	size_t	i;

	i = 0;
	while (s && s[i])
		i++;
	return (i);
}

int	has_newline(const char *s)
{
	int	i;

	i = 0;
	while (s && s[i])
	{
		if (s[i] == '\n')
			return (1);
		i++;
	}
	return (0);
}

char	*ft_strjoin(char *s1, char *s2)
{
	char	*res;
	size_t	i;
	size_t	j;

	res = malloc(ft_strlen(s1) + ft_strlen(s2) + 1);
	if (!res)
	{
		free(s1);
		return (NULL);
	}
	i = 0;
	while (s1 && s1[i])
	{
		res[i] = s1[i];
		i++;
	}
	j = 0;
	while (s2[j])
	{
		res[i + j] = s2[j];
		j++;
	}
	res[i + j] = '\0';
	free(s1);
	return (res);
}

char	*get_line(char *left_over)
{
	char	*line;
	int		i;
	int		j;

	i = 0;
	while (left_over[i] && left_over[i] != '\n')
		i++;
	line = malloc(i + (left_over[i] == '\n') + 1);
	if (!line)
		return (NULL);
	j = 0;
	while (j < i)
	{
		line[j] = left_over[j];
		j++;
	}
	if (left_over[i] == '\n')
		line[j++] = '\n';
	line[j] = '\0';
	return (line);
}

char	*update_left_over(char *left_over)
{
	char	*tmp;
	int		i;
	int		j;

	i = 0;
	while (left_over[i] && left_over[i] != '\n')
		i++;
	if (left_over[i] == '\n')
		i++;
	tmp = malloc(ft_strlen(left_over + i) + 1);
	if (!tmp)
		return (NULL);
	j = 0;
	while (left_over[i])
		tmp[j++] = left_over[i++];
	tmp[j] = '\0';
	return (tmp);
}
