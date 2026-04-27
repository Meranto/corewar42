/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_store.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amert <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 16:00:00 by amert             #+#    #+#             */
/*   Updated: 2026/04/27 16:00:00 by amert            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "vm.h"

void	op_st(t_vm *vm, t_proc *p, int t[], int v[])
{
	int	value;
	int	addr;

	if (v[0] < 1 || v[0] > REG_NUMBER)
		return ;
	value = p->regs[v[0]];
	if (t[1] == PARAM_REGISTER)
	{
		if (v[1] < 1 || v[1] > REG_NUMBER)
			return ;
		p->regs[v[1]] = value;
		return ;
	}
	addr = p->pc + v[1] % IDX_MOD;
	mem_write_n(vm, addr, value, REG_SIZE);
}

void	op_sti(t_vm *vm, t_proc *p, int t[], int v[])
{
	int	a;
	int	b;
	int	addr;

	if (v[0] < 1 || v[0] > REG_NUMBER)
		return ;
	a = resolve_value(vm, p, t[1], v[1]);
	b = resolve_value(vm, p, t[2], v[2]);
	addr = p->pc + (a + b) % IDX_MOD;
	mem_write_n(vm, addr, p->regs[v[0]], REG_SIZE);
}
