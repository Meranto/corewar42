/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dump.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amert <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 16:00:00 by amert             #+#    #+#             */
/*   Updated: 2026/04/27 16:00:00 by amert            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "vm.h"

static void	put_hex_byte(unsigned char b)
{
	const char	*hex = "0123456789abcdef";

	ft_putchar_fd(hex[(b >> 4) & 0xf], 1);
	ft_putchar_fd(hex[b & 0xf], 1);
}

static void	put_addr(int addr)
{
	const char	*hex = "0123456789abcdef";
	int			i;
	char		buf[5];

	i = 3;
	while (i >= 0)
	{
		buf[i] = hex[addr & 0xf];
		addr >>= 4;
		i--;
	}
	buf[4] = '\0';
	ft_putstr_fd("0x", 1);
	ft_putstr_fd(buf, 1);
}

void	dump_memory(t_vm *vm)
{
	int	i;
	int	col;

	i = 0;
	col = 0;
	while (i < MEM_SIZE)
	{
		if (col == 0)
		{
			put_addr(i);
			ft_putstr_fd(" : ", 1);
		}
		put_hex_byte(vm->mem[i]);
		col++;
		if (col == 32)
		{
			ft_putchar_fd('\n', 1);
			col = 0;
		}
		else
			ft_putchar_fd(' ', 1);
		i++;
	}
}
