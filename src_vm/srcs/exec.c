/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amert <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 16:00:00 by amert             #+#    #+#             */
/*   Updated: 2026/04/27 16:00:00 by amert            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "vm.h"

static void	dispatch_a(t_vm *vm, t_proc *p, int t[], int v[])
{
	int	op;

	op = p->pending_op;
	if (op == 1)
		op_live(vm, p, v);
	else if (op == 2)
		op_ld(vm, p, t, v);
	else if (op == 3)
		op_st(vm, p, t, v);
	else if (op == 4)
		op_add(vm, p, v);
	else if (op == 5)
		op_sub(vm, p, v);
	else if (op == 6)
		op_and(vm, p, t, v);
	else if (op == 7)
		op_or(vm, p, t, v);
	else if (op == 8)
		op_xor(vm, p, t, v);
}

static void	dispatch_b(t_vm *vm, t_proc *p, int t[], int v[])
{
	int	op;

	op = p->pending_op;
	if (op == 10)
		op_ldi(vm, p, t, v);
	else if (op == 11)
		op_sti(vm, p, t, v);
	else if (op == 12)
		op_fork(vm, p, v);
	else if (op == 13)
		op_lld(vm, p, t, v);
	else if (op == 14)
		op_lldi(vm, p, t, v);
	else if (op == 15)
		op_lfork(vm, p, v);
	else if (op == 16)
		op_aff(vm, p, v);
}

static int	dispatch_op(t_vm *vm, t_proc *p, int t[], int v[])
{
	int	op;
	int	prev_carry;

	op = p->pending_op;
	if (op == 9)
	{
		prev_carry = p->carry;
		op_zjmp(vm, p, v);
		if (prev_carry)
			return (1);
		return (0);
	}
	if (op >= 1 && op <= 8)
		dispatch_a(vm, p, t, v);
	else
		dispatch_b(vm, p, t, v);
	return (0);
}

int	exec_instr(t_vm *vm, t_proc *p)
{
	int	types[MAX_ARGS_NUMBER];
	int	values[MAX_ARGS_NUMBER];
	int	size;

	size = decode_args(vm, p, types, values);
	if (size < 0 || !validate_types(p->pending_op, types))
	{
		if (size <= 0)
			size = 1;
		p->pc = (p->pc + size) % MEM_SIZE;
		return (0);
	}
	if (dispatch_op(vm, p, types, values))
		return (1);
	p->pc = (p->pc + size) % MEM_SIZE;
	return (1);
}
