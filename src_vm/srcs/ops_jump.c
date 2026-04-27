/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_jump.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amert <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 16:00:00 by amert             #+#    #+#             */
/*   Updated: 2026/04/27 16:00:00 by amert            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "vm.h"

static t_proc	*clone_proc(t_vm *vm, t_proc *parent, int new_pc)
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

void	op_zjmp(t_vm *vm, t_proc *p, int v[])
{
	int	dest;

	(void)vm;
	if (!p->carry)
		return ;
	dest = p->pc + v[0] % IDX_MOD;
	dest = dest % MEM_SIZE;
	if (dest < 0)
		dest += MEM_SIZE;
	p->pc = dest;
}

void	op_fork(t_vm *vm, t_proc *p, int v[])
{
	int		new_pc;
	t_proc	*child;

	new_pc = p->pc + v[0] % IDX_MOD;
	new_pc = new_pc % MEM_SIZE;
	if (new_pc < 0)
		new_pc += MEM_SIZE;
	child = clone_proc(vm, p, new_pc);
	add_proc(vm, child);
}
