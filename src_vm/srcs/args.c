/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   args.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amert <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 16:00:00 by amert             #+#    #+#             */
/*   Updated: 2026/04/27 16:00:00 by amert            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "vm.h"

static int	parse_int_arg(const char *s)
{
	int	v;
	int	i;
	int	sign;

	v = 0;
	i = 0;
	sign = 1;
	if (s[0] == '-')
	{
		sign = -1;
		i++;
	}
	while (s[i] >= '0' && s[i] <= '9')
	{
		v = v * 10 + s[i] - '0';
		i++;
	}
	if (s[i] != '\0')
		vm_error("invalid number");
	return (v * sign);
}

static void	add_champion(t_vm *vm, const char *path, int forced_num)
{
	t_champ	*c;

	if (vm->nb_champs >= MAX_PLAYERS)
		vm_error("too many champions");
	c = &vm->champs[vm->nb_champs];
	if (forced_num != 0)
		c->number = forced_num;
	else
		c->number = vm->nb_champs + 1;
	if (load_champion(vm, c, path) != 0)
		vm_error("failed to load champion");
	vm->nb_champs++;
}

static int	handle_flag(t_vm *vm, char **argv, int i, int *next_num)
{
	if (!ft_strncmp(argv[i], "-dump", 6))
	{
		if (!argv[i + 1])
			vm_error("-dump needs cycles");
		vm->dump_cycle = parse_int_arg(argv[i + 1]);
		vm->do_dump = 1;
		return (i + 2);
	}
	if (!ft_strncmp(argv[i], "-n", 3))
	{
		if (!argv[i + 1])
			vm_error("-n needs number");
		*next_num = parse_int_arg(argv[i + 1]);
		return (i + 2);
	}
	add_champion(vm, argv[i], *next_num);
	*next_num = 0;
	return (i + 1);
}

void	parse_args(t_vm *vm, int argc, char **argv)
{
	int	i;
	int	next_num;

	next_num = 0;
	i = 1;
	while (i < argc)
		i = handle_flag(vm, argv, i, &next_num);
	if (vm->nb_champs == 0)
		vm_error("no champions provided");
}
