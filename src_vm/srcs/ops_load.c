/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_load.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amert <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 16:00:00 by amert             #+#    #+#             */
/*   Updated: 2026/04/27 16:00:00 by amert            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "vm.h"

void	op_ld(t_vm *vm, t_proc *p, int t[], int v[])
{
	int	value;

	if (v[1] < 1 || v[1] > REG_NUMBER)
		return ;
	value = resolve_value(vm, p, t[0], v[0]);
	p->regs[v[1]] = value;
	p->carry = (value == 0);
}

void	op_ldi(t_vm *vm, t_proc *p, int t[], int v[])
{
	int	a;
	int	b;
	int	addr;
	int	value;

	if (v[2] < 1 || v[2] > REG_NUMBER)
		return ;
	a = resolve_value(vm, p, t[0], v[0]);
	b = resolve_value(vm, p, t[1], v[1]);
	addr = p->pc + (a + b) % IDX_MOD;
	value = mem_read_n(vm, addr, REG_SIZE);
	p->regs[v[2]] = value;
	p->carry = (value == 0);
}
