/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hamkaddo <hamkaddo@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 18:55:21 by hamkaddo          #+#    #+#             */
/*   Updated: 2026/12/15 16:16:54 by hamkaddo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

size_t	ft_strlen(char *str)
{
	size_t	i;

	i = 0;
	if (!str)
		return (0);
	while (str[i])
		i++;
	return (i);
}

char	*ft_strjoin(char const *s1, char const *s2)
{
	char	*result;
	size_t	i;
	size_t	j;

	if (!s1)
		s1 = "";
	result = malloc(ft_strlen((char *) s1) + ft_strlen((char *) s2) + 1);
	if (!result)
		return (NULL);
	i = 0;
	while (s1[i])
	{
		result[i] = s1[i];
		i++;
	}
	j = 0;
	while (s2[j])
		result[i++] = s2[j++];
	result[i] = '\0';
	return (result);
}

int	has_newline(char *str)
{
	int	i;

	i = 0;
	if (!str)
		return (0);
	while (str[i])
	{
		if (str[i] == '\n')
			return (1);
		i++;
	}
	return (0);
}

char	*get_line(char *left_over)
{
	char	*line;
	int		i;

	i = 0;
	if (!left_over || !left_over[0])
		return (NULL);
	while (left_over[i] && left_over[i] != '\n')
		i++;
	if (left_over[i] == '\n')
		i++;
	line = malloc(i + 1);
	if (!line)
		return (NULL);
	i = 0;
	while (left_over[i] && left_over[i] != '\n')
	{
		line[i] = left_over[i];
		i++;
	}
	if (left_over[i] == '\n')
		line[i++] = '\n';
	line[i] = '\0';
	return (line);
}

char	*update_left_over(char *left_over)
{
	char	*result;
	int		i;
	int		j;

	i = 0;
	while (left_over[i] && left_over[i] != '\n')
		i++;
	if (left_over[i] == '\n')
		i++;
	if (!left_over[i])
		return (NULL);
	result = malloc(ft_strlen(left_over + i) + 1);
	if (!result)
		return (NULL);
	j = 0;
	while (left_over[i])
		result[j++] = left_over[i++];
	result[j] = '\0';
	return (result);
}
