/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mem.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amert <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 16:00:00 by amert             #+#    #+#             */
/*   Updated: 2026/04/27 16:00:00 by amert            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "vm.h"

static int	wrap(int addr)
{
	addr = addr % MEM_SIZE;
	if (addr < 0)
		addr += MEM_SIZE;
	return (addr);
}

int	mem_read_byte(t_vm *vm, int addr)
{
	return (vm->mem[wrap(addr)]);
}

int	mem_read_n(t_vm *vm, int addr, int n)
{
	int	i;
	int	v;

	v = 0;
	i = 0;
	while (i < n)
	{
		v = (v << 8) | vm->mem[wrap(addr + i)];
		i++;
	}
	if (n == 1 && (v & 0x80))
		v |= ~0xff;
	if (n == 2 && (v & 0x8000))
		v |= ~0xffff;
	return (v);
}

void	mem_write_n(t_vm *vm, int addr, int value, int n)
{
	int	i;

	i = 0;
	while (i < n)
	{
		vm->mem[wrap(addr + i)] = (unsigned char)((value
					>> ((n - 1 - i) * 8)) & 0xff);
		i++;
	}
}
