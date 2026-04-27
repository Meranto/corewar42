/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   champ_load.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amert <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 16:00:00 by amert             #+#    #+#             */
/*   Updated: 2026/04/27 16:00:00 by amert            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "vm.h"

static int	read_full(int fd, void *buf, int n)
{
	int	got;
	int	r;

	got = 0;
	while (got < n)
	{
		r = read(fd, (char *)buf + got, n - got);
		if (r <= 0)
			return (-1);
		got += r;
	}
	return (0);
}

static int	read_be(int fd, int n)
{
	unsigned char	buf[4];
	int				v;
	int				i;

	if (read_full(fd, buf, n) < 0)
		return (-1);
	v = 0;
	i = 0;
	while (i < n)
	{
		v = (v << 8) | buf[i];
		i++;
	}
	return (v);
}

static int	parse_header(int fd, t_champ *c)
{
	int	magic;

	magic = read_be(fd, 4);
	if (magic != COREWAR_EXEC_MAGIC)
		return (-1);
	if (read_full(fd, c->name, PROG_NAME_LENGTH + 1) < 0)
		return (-1);
	if (lseek(fd, 3, SEEK_CUR) < 0)
		return (-1);
	c->size = read_be(fd, 4);
	if (c->size <= 0 || c->size > CHAMP_MAX_SIZE)
		return (-1);
	if (read_full(fd, c->comment, COMMENT_LENGTH + 1) < 0)
		return (-1);
	if (lseek(fd, 3, SEEK_CUR) < 0)
		return (-1);
	return (0);
}

int	load_champion(t_vm *vm, t_champ *c, const char *path)
{
	int	fd;

	(void)vm;
	c->path = (char *)path;
	fd = open(path, O_RDONLY);
	if (fd < 0)
		return (perror(path), -1);
	if (parse_header(fd, c) < 0)
		return (close(fd), -1);
	c->name[PROG_NAME_LENGTH] = '\0';
	c->comment[COMMENT_LENGTH] = '\0';
	c->body = malloc(c->size);
	if (!c->body)
		return (close(fd), -1);
	if (read_full(fd, c->body, c->size) < 0)
	{
		free(c->body);
		c->body = NULL;
		return (close(fd), -1);
	}
	close(fd);
	return (0);
}
