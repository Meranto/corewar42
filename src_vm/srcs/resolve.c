/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   resolve.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amert <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 16:00:00 by amert             #+#    #+#             */
/*   Updated: 2026/04/27 16:00:00 by amert            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "vm.h"

int	resolve_value(t_vm *vm, t_proc *p, int type, int raw)
{
	if (type == PARAM_REGISTER)
	{
		if (raw < 1 || raw > REG_NUMBER)
			return (0);
		return (p->regs[raw]);
	}
	if (type == PARAM_DIRECT)
		return (raw);
	return (mem_read_n(vm, p->pc + raw % IDX_MOD, REG_SIZE));
}

int	resolve_long(t_vm *vm, t_proc *p, int type, int raw)
{
	if (type == PARAM_REGISTER)
	{
		if (raw < 1 || raw > REG_NUMBER)
			return (0);
		return (p->regs[raw]);
	}
	if (type == PARAM_DIRECT)
		return (raw);
	return (mem_read_n(vm, p->pc + raw, REG_SIZE));
}
