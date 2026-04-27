/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amert <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 16:00:00 by amert             #+#    #+#             */
/*   Updated: 2026/04/27 16:00:00 by amert            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "asm.h"

static int	check_extension(const char *path)
{
	int	len;

	len = ft_strlen(path);
	if (len < 3 || path[len - 2] != '.' || path[len - 1] != 's')
		return (0);
	return (1);
}

static int	assemble_one(const char *path)
{
	t_asm			a;
	unsigned char	*body;
	int				size;
	char			*out_path;

	ft_bzero(&a, sizeof(t_asm));
	a.src = read_file(path);
	if (!a.src)
		return (1);
	parse_source(&a);
	encode_program(&a, &body, &size);
	a.total_size = size;
	out_path = replace_extension(path);
	if (!out_path)
		return (free(body), free_asm(&a), 1);
	write_cor_file(&a, out_path, body, size);
	free(out_path);
	free(body);
	free_asm(&a);
	return (0);
}

int	main(int argc, char **argv)
{
	if (argc != 2)
	{
		ft_putstr_fd("Usage: ./asm <source.s>\n", 2);
		return (1);
	}
	if (!check_extension(argv[1]))
	{
		ft_putstr_fd("Error: source file must end in .s\n", 2);
		return (1);
	}
	return (assemble_one(argv[1]));
}
