/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amert <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 16:00:00 by amert             #+#    #+#             */
/*   Updated: 2026/04/27 16:00:00 by amert            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "vm.h"

static void	announce_intro(t_vm *vm)
{
	int	i;

	ft_putstr_fd("Introducing contestants...\n", 1);
	i = 0;
	while (i < vm->nb_champs)
	{
		ft_putstr_fd("* Player ", 1);
		ft_putnbr_fd(vm->champs[i].number, 1);
		ft_putstr_fd(", weighing ", 1);
		ft_putnbr_fd(vm->champs[i].size, 1);
		ft_putstr_fd(" bytes, \"", 1);
		ft_putstr_fd(vm->champs[i].name, 1);
		ft_putstr_fd("\" (\"", 1);
		ft_putstr_fd(vm->champs[i].comment, 1);
		ft_putstr_fd("\") !\n", 1);
		i++;
	}
}

static void	cleanup(t_vm *vm)
{
	int	i;

	free_procs(vm);
	i = 0;
	while (i < vm->nb_champs)
	{
		if (vm->champs[i].body)
			free(vm->champs[i].body);
		i++;
	}
}

int	main(int argc, char **argv)
{
	t_vm	vm;

	ft_bzero(&vm, sizeof(t_vm));
	vm.next_pid = 1;
	parse_args(&vm, argc, argv);
	init_memory(&vm);
	announce_intro(&vm);
	run_game(&vm);
	cleanup(&vm);
	return (0);
}
