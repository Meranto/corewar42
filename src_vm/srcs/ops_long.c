/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_long.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amert <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 16:00:00 by amert             #+#    #+#             */
/*   Updated: 2026/04/27 16:00:00 by amert            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "vm.h"

static t_proc	*clone_proc_long(t_vm *vm, t_proc *parent, int new_pc)
{
	t_proc	*c;
	int		i;

	c = new_proc(vm, new_pc, parent->owner);
	i = 0;
	while (i <= REG_NUMBER)
	{
		c->regs[i] = parent->regs[i];
		i++;
	}
	c->carry = parent->carry;
	c->last_live_cycle = parent->last_live_cycle;
	return (c);
}

void	op_lld(t_vm *vm, t_proc *p, int t[], int v[])
{
	int	value;

	if (v[1] < 1 || v[1] > REG_NUMBER)
		return ;
	value = resolve_long(vm, p, t[0], v[0]);
	p->regs[v[1]] = value;
	p->carry = (value == 0);
}

void	op_lldi(t_vm *vm, t_proc *p, int t[], int v[])
{
	int	a;
	int	b;
	int	addr;
	int	value;

	if (v[2] < 1 || v[2] > REG_NUMBER)
		return ;
	a = resolve_value(vm, p, t[0], v[0]);
	b = resolve_value(vm, p, t[1], v[1]);
	addr = p->pc + (a + b);
	value = mem_read_n(vm, addr, REG_SIZE);
	p->regs[v[2]] = value;
	p->carry = (value == 0);
}

void	op_lfork(t_vm *vm, t_proc *p, int v[])
{
	int		new_pc;
	t_proc	*child;

	new_pc = p->pc + v[0];
	new_pc = new_pc % MEM_SIZE;
	if (new_pc < 0)
		new_pc += MEM_SIZE;
	child = clone_proc_long(vm, p, new_pc);
	add_proc(vm, child);
}
