/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_misc.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amert <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 16:00:00 by amert             #+#    #+#             */
/*   Updated: 2026/04/27 16:00:00 by amert            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "vm.h"

static void	announce_alive(t_vm *vm, int player_num)
{
	int	i;

	i = 0;
	while (i < vm->nb_champs)
	{
		if (vm->champs[i].number == player_num)
		{
			ft_putstr_fd("A process shows that player ", 1);
			ft_putnbr_fd(player_num, 1);
			ft_putstr_fd(" (", 1);
			ft_putstr_fd(vm->champs[i].name, 1);
			ft_putstr_fd(") is alive.\n", 1);
			vm->champs[i].alive_count++;
			vm->champs[i].last_live_cycle = vm->cycle;
			vm->last_alive_player = player_num;
			return ;
		}
		i++;
	}
}

void	op_live(t_vm *vm, t_proc *p, int v[])
{
	p->last_live_cycle = vm->cycle;
	vm->live_since_check++;
	announce_alive(vm, v[0]);
}

void	op_aff(t_vm *vm, t_proc *p, int v[])
{
	int		reg;
	char	c;

	(void)vm;
	reg = v[0];
	if (reg < 1 || reg > REG_NUMBER)
		return ;
	c = (char)(p->regs[reg] & 0xff);
	ft_putchar_fd(c, 1);
}
