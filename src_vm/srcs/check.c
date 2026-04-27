/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amert <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 16:00:00 by amert             #+#    #+#             */
/*   Updated: 2026/04/27 16:00:00 by amert            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "vm.h"

static void	kill_dead_procs(t_vm *vm)
{
	t_proc	*it;
	t_proc	*prev;
	t_proc	*next;
	long	threshold;

	threshold = vm->cycle - vm->cycle_to_die;
	prev = NULL;
	it = vm->procs;
	while (it)
	{
		next = it->next;
		if (it->last_live_cycle <= threshold)
		{
			if (prev)
				prev->next = next;
			else
				vm->procs = next;
			free(it);
		}
		else
			prev = it;
		it = next;
	}
}

static void	update_cycle_to_die(t_vm *vm)
{
	if (vm->live_since_check >= NBR_LIVE)
	{
		vm->cycle_to_die -= CYCLE_DELTA;
		vm->checks_without_decrease = 0;
	}
	else
	{
		vm->checks_without_decrease++;
		if (vm->checks_without_decrease >= MAX_CHECKS)
		{
			vm->cycle_to_die -= CYCLE_DELTA;
			vm->checks_without_decrease = 0;
		}
	}
	if (vm->cycle_to_die < 0)
		vm->cycle_to_die = 0;
}

int	check_cycle(t_vm *vm)
{
	kill_dead_procs(vm);
	update_cycle_to_die(vm);
	vm->live_since_check = 0;
	vm->cycles_since_check = 0;
	if (!vm->procs)
		return (-1);
	return (0);
}
