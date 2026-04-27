/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_source.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amert <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 16:00:00 by amert             #+#    #+#             */
/*   Updated: 2026/04/27 16:00:00 by amert            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "asm.h"

static char	*grow_buffer(char *buf, int *cap)
{
	char	*new_buf;

	new_buf = malloc(*cap * 2);
	if (!new_buf)
		return (free(buf), NULL);
	ft_memcpy(new_buf, buf, *cap);
	free(buf);
	*cap *= 2;
	return (new_buf);
}

static char	*read_loop(int fd, char *buf, int *len, int *cap)
{
	int	r;

	r = read(fd, buf + *len, *cap - *len - 1);
	while (r > 0)
	{
		*len += r;
		if (*len + 1 >= *cap)
		{
			buf = grow_buffer(buf, cap);
			if (!buf)
				return (NULL);
		}
		r = read(fd, buf + *len, *cap - *len - 1);
	}
	if (r < 0)
		return (free(buf), NULL);
	return (buf);
}

char	*read_file(const char *path)
{
	int		fd;
	char	*buf;
	int		cap;
	int		len;

	fd = open(path, O_RDONLY);
	if (fd < 0)
		return (perror(path), NULL);
	cap = 4096;
	len = 0;
	buf = malloc(cap);
	if (!buf)
		return (close(fd), NULL);
	buf = read_loop(fd, buf, &len, &cap);
	close(fd);
	if (!buf)
		return (NULL);
	buf[len] = '\0';
	return (buf);
}

char	*replace_extension(const char *path)
{
	int		len;
	char	*out;

	len = ft_strlen(path);
	out = malloc(len + 3);
	if (!out)
		return (NULL);
	ft_memcpy(out, path, len - 1);
	out[len - 1] = 'c';
	out[len] = 'o';
	out[len + 1] = 'r';
	out[len + 2] = '\0';
	return (out);
}
