/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amert <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 16:00:00 by amert             #+#    #+#             */
/*   Updated: 2026/04/27 16:00:00 by amert            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "vm.h"

static void	tick_proc(t_vm *vm, t_proc *p)
{
	int	op;

	if (p->wait_cycles == 0 && p->pending_op == 0)
	{
		op = mem_read_byte(vm, p->pc);
		if (op < 1 || op > 16)
		{
			p->pc = (p->pc + 1) % MEM_SIZE;
			return ;
		}
		p->pending_op = op;
		p->wait_cycles = g_op_tab[op].nb_cycles;
	}
	if (p->wait_cycles > 0)
		p->wait_cycles--;
	if (p->wait_cycles == 0 && p->pending_op != 0)
	{
		exec_instr(vm, p);
		p->pending_op = 0;
	}
}

static void	tick_all(t_vm *vm)
{
	t_proc	*p;

	p = vm->procs;
	while (p)
	{
		tick_proc(vm, p);
		p = p->next;
	}
}

void	run_game(t_vm *vm)
{
	if (vm->do_dump && vm->dump_cycle == 0)
		return (dump_memory(vm));
	while (vm->procs)
	{
		vm->cycle++;
		vm->cycles_since_check++;
		tick_all(vm);
		if (vm->do_dump && vm->cycle == vm->dump_cycle)
		{
			dump_memory(vm);
			return ;
		}
		if (vm->cycles_since_check >= vm->cycle_to_die)
		{
			if (check_cycle(vm) < 0)
				break ;
		}
	}
	announce_winner(vm);
}
