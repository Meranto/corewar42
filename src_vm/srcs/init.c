/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amert <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 16:00:00 by amert             #+#    #+#             */
/*   Updated: 2026/04/27 16:00:00 by amert            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "vm.h"

static int	check_unique_numbers(t_vm *vm)
{
	int	i;
	int	j;

	i = 0;
	while (i < vm->nb_champs)
	{
		j = i + 1;
		while (j < vm->nb_champs)
		{
			if (vm->champs[i].number == vm->champs[j].number)
				return (-1);
			j++;
		}
		i++;
	}
	return (0);
}

static void	place_champion(t_vm *vm, int idx)
{
	int	addr;
	int	i;

	addr = (MEM_SIZE / vm->nb_champs) * idx;
	vm->champs[idx].start_addr = addr;
	i = 0;
	while (i < vm->champs[idx].size)
	{
		vm->mem[(addr + i) % MEM_SIZE] = vm->champs[idx].body[i];
		i++;
	}
}

static void	spawn_initial(t_vm *vm, int idx)
{
	t_proc	*p;

	p = new_proc(vm, vm->champs[idx].start_addr, idx);
	p->regs[1] = vm->champs[idx].number;
	add_proc(vm, p);
}

void	init_memory(t_vm *vm)
{
	int	i;

	if (check_unique_numbers(vm) < 0)
		vm_error("duplicate player numbers");
	ft_bzero(vm->mem, MEM_SIZE);
	i = 0;
	while (i < vm->nb_champs)
	{
		place_champion(vm, i);
		i++;
	}
	i = 0;
	while (i < vm->nb_champs)
	{
		spawn_initial(vm, i);
		i++;
	}
	vm->cycle_to_die = CYCLE_TO_DIE;
	vm->cycle = 0;
	vm->cycles_since_check = 0;
	vm->live_since_check = 0;
	vm->checks_without_decrease = 0;
}
