/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_arith.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amert <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 16:00:00 by amert             #+#    #+#             */
/*   Updated: 2026/04/27 16:00:00 by amert            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "vm.h"

void	op_add(t_vm *vm, t_proc *p, int v[])
{
	int	r;

	(void)vm;
	if (v[0] < 1 || v[0] > REG_NUMBER || v[1] < 1 || v[1] > REG_NUMBER
		|| v[2] < 1 || v[2] > REG_NUMBER)
		return ;
	r = p->regs[v[0]] + p->regs[v[1]];
	p->regs[v[2]] = r;
	p->carry = (r == 0);
}

void	op_sub(t_vm *vm, t_proc *p, int v[])
{
	int	r;

	(void)vm;
	if (v[0] < 1 || v[0] > REG_NUMBER || v[1] < 1 || v[1] > REG_NUMBER
		|| v[2] < 1 || v[2] > REG_NUMBER)
		return ;
	r = p->regs[v[0]] - p->regs[v[1]];
	p->regs[v[2]] = r;
	p->carry = (r == 0);
}

void	op_and(t_vm *vm, t_proc *p, int t[], int v[])
{
	int	r;

	if (v[2] < 1 || v[2] > REG_NUMBER)
		return ;
	r = resolve_value(vm, p, t[0], v[0]) & resolve_value(vm, p, t[1], v[1]);
	p->regs[v[2]] = r;
	p->carry = (r == 0);
}

void	op_or(t_vm *vm, t_proc *p, int t[], int v[])
{
	int	r;

	if (v[2] < 1 || v[2] > REG_NUMBER)
		return ;
	r = resolve_value(vm, p, t[0], v[0]) | resolve_value(vm, p, t[1], v[1]);
	p->regs[v[2]] = r;
	p->carry = (r == 0);
}

void	op_xor(t_vm *vm, t_proc *p, int t[], int v[])
{
	int	r;

	if (v[2] < 1 || v[2] > REG_NUMBER)
		return ;
	r = resolve_value(vm, p, t[0], v[0]) ^ resolve_value(vm, p, t[1], v[1]);
	p->regs[v[2]] = r;
	p->carry = (r == 0);
}
