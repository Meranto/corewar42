/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   proc.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amert <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 16:00:00 by amert             #+#    #+#             */
/*   Updated: 2026/04/27 16:00:00 by amert            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "vm.h"

t_proc	*new_proc(t_vm *vm, int pc, int owner)
{
	t_proc	*p;

	p = malloc(sizeof(t_proc));
	if (!p)
		vm_error("out of memory");
	ft_bzero(p, sizeof(t_proc));
	p->pid = vm->next_pid++;
	p->pc = pc % MEM_SIZE;
	if (p->pc < 0)
		p->pc += MEM_SIZE;
	p->owner = owner;
	p->wait_cycles = 0;
	p->pending_op = 0;
	p->last_live_cycle = 0;
	p->next = NULL;
	return (p);
}

void	add_proc(t_vm *vm, t_proc *p)
{
	p->next = vm->procs;
	vm->procs = p;
}

void	free_procs(t_vm *vm)
{
	t_proc	*it;
	t_proc	*next;

	it = vm->procs;
	while (it)
	{
		next = it->next;
		free(it);
		it = next;
	}
	vm->procs = NULL;
}
