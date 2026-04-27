/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   op_lookup.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amert <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 16:00:00 by amert             #+#    #+#             */
/*   Updated: 2026/04/27 16:00:00 by amert            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "asm.h"

int	find_op(const char *name)
{
	int	i;

	i = 1;
	while (i < 17)
	{
		if (!ft_strncmp(g_op_tab[i].name, name, ft_strlen(name) + 1))
			return (i);
		i++;
	}
	return (-1);
}

int	needs_acb(int opcode)
{
	if (opcode < 1 || opcode > 16)
		return (0);
	return (g_op_tab[opcode].has_pcode);
}

static int	arg_size(int type, int has_idx)
{
	if (type == PARAM_REGISTER)
		return (1);
	if (type == PARAM_DIRECT)
	{
		if (has_idx)
			return (IND_SIZE);
		return (DIR_SIZE);
	}
	if (type == PARAM_INDIRECT)
		return (IND_SIZE);
	return (0);
}

int	instr_size(t_instr *in)
{
	int	size;
	int	i;
	int	has_idx;

	size = 1;
	has_idx = g_op_tab[in->opcode].has_idx;
	if (g_op_tab[in->opcode].has_pcode)
		size += 1;
	i = 0;
	while (i < in->nb_args)
	{
		size += arg_size(in->args[i].type, has_idx);
		i++;
	}
	return (size);
}
