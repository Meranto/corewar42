/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   encoder_args.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amert <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 16:00:00 by amert             #+#    #+#             */
/*   Updated: 2026/04/27 16:00:00 by amert            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "asm.h"

void	write_be(unsigned char *dst, int value, int size)
{
	int	i;

	i = 0;
	while (i < size)
	{
		dst[i] = (unsigned char)((value >> ((size - 1 - i) * 8)) & 0xff);
		i++;
	}
}

int	type_to_code(int type)
{
	if (type == PARAM_REGISTER)
		return (REG_CODE);
	if (type == PARAM_DIRECT)
		return (DIR_CODE);
	if (type == PARAM_INDIRECT)
		return (IND_CODE);
	return (0);
}

static int	resolve_value(t_asm *a, t_instr *in, int idx)
{
	int	target;

	if (in->args[idx].label)
	{
		if (!find_label_offset(a, in->args[idx].label, &target))
			asm_error(a, "undefined label");
		return (target - in->offset);
	}
	return (in->args[idx].value);
}

int	encode_arg(t_asm *a, t_instr *in, int idx, unsigned char *dst)
{
	int	type;
	int	has_idx;
	int	value;

	type = in->args[idx].type;
	has_idx = g_op_tab[in->opcode].has_idx;
	if (type == PARAM_REGISTER)
	{
		dst[0] = (unsigned char)in->args[idx].reg;
		return (1);
	}
	value = resolve_value(a, in, idx);
	if (type == PARAM_INDIRECT)
	{
		write_be(dst, value, IND_SIZE);
		return (IND_SIZE);
	}
	if (has_idx)
	{
		write_be(dst, value, IND_SIZE);
		return (IND_SIZE);
	}
	write_be(dst, value, DIR_SIZE);
	return (DIR_SIZE);
}
