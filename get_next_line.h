/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hamkaddo <hamkaddo@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 14:49:30 by hamkaddo          #+#    #+#             */
/*   Updated: 2026/12/15 13:34:55 by hamkaddo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H
# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 2
# endif

# include <unistd.h>
# include <fcntl.h>
# include <stdlib.h>

# include <stddef.h>

size_t	ft_strlen(const char *s);

char	*ft_strjoin(char *s1, char *s2);
char	*get_line(char *left_over);
int		has_newline(const char *s);
char	*get_next_line(int fd);
char	*update_left_over(char *left_over);
char	*get_next_line(int fd);

#endif // GET_NEXT_LINE_H
