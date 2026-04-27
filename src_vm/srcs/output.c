/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   output.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amert <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 16:00:00 by amert             #+#    #+#             */
/*   Updated: 2026/04/27 16:00:00 by amert            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "vm.h"

static t_champ	*find_winner(t_vm *vm)
{
	t_champ	*winner;
	long	best_cycle;
	int		i;

	winner = NULL;
	best_cycle = -1;
	i = 0;
	while (i < vm->nb_champs)
	{
		if (vm->champs[i].alive_count > 0
			&& vm->champs[i].last_live_cycle >= best_cycle)
		{
			winner = &vm->champs[i];
			best_cycle = vm->champs[i].last_live_cycle;
		}
		i++;
	}
	if (!winner && vm->nb_champs > 0)
		winner = &vm->champs[vm->nb_champs - 1];
	return (winner);
}

void	announce_winner(t_vm *vm)
{
	t_champ	*w;

	w = find_winner(vm);
	if (!w)
		return ;
	ft_putstr_fd("Contestant ", 1);
	ft_putnbr_fd(w->number, 1);
	ft_putstr_fd(", \"", 1);
	ft_putstr_fd(w->name, 1);
	ft_putstr_fd("\", has won !\n", 1);
}
