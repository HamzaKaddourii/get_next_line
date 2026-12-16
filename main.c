/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hamkaddo <hamkaddo@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 19:08:53 by hamkaddo          #+#    #+#             */
/*   Updated: 2026/12/16 14:56:27 by hamkaddo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>

static int	g_tests = 0;
static int	g_failed = 0;

static void	check(char *name, char *got, char *expected)
{
	g_tests++;
	if ((!got && !expected) || (got && expected && strcmp(got, expected) == 0))
		printf("\033[32m[OK]\033[0m %s\n", name);
	else
	{
		printf("\033[31m[KO]\033[0m %s\n", name);
		printf("  Expected: [%s]\n", expected ? expected : "NULL");
		printf("  Got:      [%s]\n", got ? got : "NULL");
		g_failed++;
	}
	free(got);
}

static void	create_file(char *name, char *content)
{
	int	fd = open(name, O_CREAT | O_WRONLY | O_TRUNC, 0644);

	if (fd < 0)
	{
		perror("open");
		exit(1);
	}
	write(fd, content, strlen(content));
	close(fd);
}

static void	test_basic(void)
{
	int	fd;

	printf("\n===== BASIC TESTS =====\n");
	create_file("t_empty", "");
	fd = open("t_empty", O_RDONLY);
	check("Empty file", get_next_line(fd), NULL);
	close(fd);
	create_file("t_one", "hello");
	fd = open("t_one", O_RDONLY);
	check("One line without newline", get_next_line(fd), "hello");
	check("EOF after one line", get_next_line(fd), NULL);
	close(fd);
	create_file("t_newline", "\n");
	fd = open("t_newline", O_RDONLY);
	check("Single newline", get_next_line(fd), "\n");
	check("EOF after newline", get_next_line(fd), NULL);
	close(fd);
	create_file("t_lines", "one\ntwo\nthree\n");
	fd = open("t_lines", O_RDONLY);
	check("Line 1", get_next_line(fd), "one\n");
	check("Line 2", get_next_line(fd), "two\n");
	check("Line 3", get_next_line(fd), "three\n");
	check("EOF after final newline", get_next_line(fd), NULL);
	close(fd);
}

static void	test_newlines(void)
{
	int	fd;

	printf("\n===== NEWLINE TESTS =====\n");
	create_file("t_many", "\n\n\n");
	fd = open("t_many", O_RDONLY);
	check("Empty line 1", get_next_line(fd), "\n");
	check("Empty line 2", get_next_line(fd), "\n");
	check("Empty line 3", get_next_line(fd), "\n");
	check("EOF after empty lines", get_next_line(fd), NULL);
	close(fd);
	create_file("t_mixed", "a\n\nb\n\n");
	fd = open("t_mixed", O_RDONLY);
	check("Mixed line 1", get_next_line(fd), "a\n");
	check("Mixed line 2", get_next_line(fd), "\n");
	check("Mixed line 3", get_next_line(fd), "b\n");
	check("Mixed line 4", get_next_line(fd), "\n");
	check("Mixed EOF", get_next_line(fd), NULL);
	close(fd);
	create_file("t_no_final", "abc\ndef");
	fd = open("t_no_final", O_RDONLY);
	check("No final newline line 1", get_next_line(fd), "abc\n");
	check("No final newline line 2", get_next_line(fd), "def");
	check("No final newline EOF", get_next_line(fd), NULL);
	close(fd);
}

static void	test_multiple_fds(void)
{
	int	fd1, fd2, fd3;

	printf("\n===== MULTIPLE FD TESTS =====\n");
	create_file("t_fd1", "A1\nA2\nA3\n");
	create_file("t_fd2", "B1\nB2\n");
	create_file("t_fd3", "C1\nC2\nC3\nC4\n");
	fd1 = open("t_fd1", O_RDONLY);
	fd2 = open("t_fd2", O_RDONLY);
	fd3 = open("t_fd3", O_RDONLY);
	check("FD1 line 1", get_next_line(fd1), "A1\n");
	check("FD2 line 1", get_next_line(fd2), "B1\n");
	check("FD3 line 1", get_next_line(fd3), "C1\n");
	check("FD1 line 2", get_next_line(fd1), "A2\n");
	check("FD3 line 2", get_next_line(fd3), "C2\n");
	check("FD2 line 2", get_next_line(fd2), "B2\n");
	check("FD1 line 3", get_next_line(fd1), "A3\n");
	check("FD2 EOF", get_next_line(fd2), NULL);
	check("FD3 line 3", get_next_line(fd3), "C3\n");
	check("FD1 EOF", get_next_line(fd1), NULL);
	check("FD3 line 4", get_next_line(fd3), "C4\n");
	check("FD3 EOF", get_next_line(fd3), NULL);
	close(fd1);
	close(fd2);
	close(fd3);
}

static void	test_invalid_fd(void)
{
	int	fd;

	printf("\n===== INVALID FD TESTS =====\n");
	check("Negative FD", get_next_line(-1), NULL);
	fd = open("t_invalid", O_CREAT | O_WRONLY | O_TRUNC, 0644);
	if (fd >= 0)
		close(fd);
	check("Closed FD", get_next_line(fd), NULL);
}

static void	test_fd_reuse(void)
{
	int	fd;

	printf("\n===== FD REUSE TEST =====\n");
	create_file("t_reuse1", "OLD1\nOLD2\n");
	create_file("t_reuse2", "NEW1\nNEW2\n");
	fd = open("t_reuse1", O_RDONLY);
	check("Old file first line", get_next_line(fd), "OLD1\n");
	close(fd);
	fd = open("t_reuse2", O_RDONLY);
	check("Reused FD first line", get_next_line(fd), "NEW1\n");
	check("Reused FD second line", get_next_line(fd), "NEW2\n");
	check("Reused FD EOF", get_next_line(fd), NULL);
	close(fd);
}

static void	test_large_line(void)
{
	int		fd;
	int		i;
	char	*content;

	printf("\n===== LARGE LINE TEST =====\n");
	content = malloc(10002);
	if (!content)
		exit(1);
	i = 0;
	while (i < 10000)
		content[i++] = 'X';
	content[i++] = '\n';
	content[i] = '\0';
	create_file("t_large", content);
	fd = open("t_large", O_RDONLY);
	check("10000 character line", get_next_line(fd), content);
	check("Large file EOF", get_next_line(fd), NULL);
	close(fd);
	free(content);
}

static void	cleanup(void)
{
	unlink("t_empty");
	unlink("t_one");
	unlink("t_newline");
	unlink("t_lines");
	unlink("t_many");
	unlink("t_mixed");
	unlink("t_no_final");
	unlink("t_fd1");
	unlink("t_fd2");
	unlink("t_fd3");
	unlink("t_invalid");
	unlink("t_reuse1");
	unlink("t_reuse2");
	unlink("t_large");
}

int	main(void)
{
	printf("\033[36m");
	printf("=================================\n");
	printf("     GET_NEXT_LINE BONUS TESTER\n");
	printf("=================================\n");
	printf("\033[0m");
	test_basic();
	test_newlines();
	test_multiple_fds();
	test_invalid_fd();
	test_fd_reuse();
	test_large_line();
	printf("\n=================================\n");
	printf("TOTAL: %d\n", g_tests);
	printf("\033[32mPASSED: %d\033[0m\n", g_tests - g_failed);
	printf("\033[31mFAILED: %d\033[0m\n", g_failed);
	printf("=================================\n");
	cleanup();
	return (g_failed != 0);
}

// #include "get_next_line_bonus.h"
// #include <stdio.h>
// #include <fcntl.h>

// int	main(void)
// {
// 	int		fd1;
// 	int		fd2;
// 	char	*line1;
// 	char	*line2;

// 	fd1 = open("hamza.txt", O_RDONLY);
// 	fd2 = open("test.txt", O_RDONLY);
// 	line1 = get_next_line(fd1);
// 	line2 = get_next_line(fd2);
// 	printf("FILE 1: %s", line1);
// 	free(line1);
// 	printf("FILE 2: %s", line2);
// 	free(line2);
// 	close(fd1);
// 	close(fd2);
// 	return (0);
// }
// #include <fcntl.h>
// #include <stdio.h>
// #include "get_next_line.h"
// int	main(void)
// {
// 	int		fd;
// 	char	*line;
// 	fd = open("test.txt", O_RDONLY);
// 	if (fd < 0)
// 		return (1);
// 	line = get_next_line(fd);
// 	printf("%s", line);
// 	free(line);
// 	close(fd);
// 	return (0);
// }
