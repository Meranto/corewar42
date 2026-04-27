/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   output.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amert <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 16:00:00 by amert             #+#    #+#             */
/*   Updated: 2026/04/27 16:00:00 by amert            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "asm.h"

void	write_be(unsigned char *dst, int value, int size);

static void	write_bytes(int fd, const void *buf, int n)
{
	int	written;
	int	r;

	written = 0;
	while (written < n)
	{
		r = write(fd, (const char *)buf + written, n - written);
		if (r <= 0)
			break ;
		written += r;
	}
}

static void	write_padded(int fd, const char *src, int total)
{
	char	*pad;

	pad = malloc(total);
	if (!pad)
		return ;
	ft_bzero(pad, total);
	ft_memcpy(pad, src, ft_strlen(src));
	write_bytes(fd, pad, total);
	free(pad);
}

static void	write_header(int fd, t_asm *a, int prog_size)
{
	unsigned char	magic[4];
	unsigned char	psize[4];
	unsigned char	pad[3];

	write_be(magic, COREWAR_EXEC_MAGIC, 4);
	write_be(psize, prog_size, 4);
	ft_bzero(pad, 3);
	write_bytes(fd, magic, 4);
	write_padded(fd, a->prog_name, PROG_NAME_LENGTH + 1);
	write_bytes(fd, pad, 3);
	write_bytes(fd, psize, 4);
	write_padded(fd, a->comment, COMMENT_LENGTH + 1);
	write_bytes(fd, pad, 3);
}

void	write_cor_file(t_asm *a, const char *path,
	unsigned char *body, int size)
{
	int	fd;

	fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd < 0)
	{
		perror(path);
		asm_error(a, "cannot open output");
	}
	write_header(fd, a, size);
	if (body && size > 0)
		write_bytes(fd, body, size);
	close(fd);
	ft_putstr_fd("Writing output program to ", 1);
	ft_putstr_fd((char *)path, 1);
	ft_putchar_fd('\n', 1);
}
