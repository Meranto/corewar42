/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_args.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amert <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 16:00:00 by amert             #+#    #+#             */
/*   Updated: 2026/04/27 16:00:00 by amert            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "vm.h"

static int	code_to_type(int code)
{
	if (code == REG_CODE)
		return (PARAM_REGISTER);
	if (code == DIR_CODE)
		return (PARAM_DIRECT);
	if (code == IND_CODE)
		return (PARAM_INDIRECT);
	return (PARAM_UNKNOWN);
}

int	validate_types(int op, int types[MAX_ARGS_NUMBER])
{
	int	i;
	int	allowed;

	i = 0;
	while (i < g_op_tab[op].nb_params)
	{
		allowed = g_op_tab[op].param_types[i];
		if (!(allowed & types[i]))
			return (0);
		i++;
	}
	return (1);
}

static int	read_one_arg(t_vm *vm, t_proc *p, int *off, int type)
{
	int	has_idx;
	int	v;
	int	size;

	has_idx = g_op_tab[p->pending_op].has_idx;
	if (type == PARAM_REGISTER)
		size = 1;
	else if (type == PARAM_INDIRECT)
		size = IND_SIZE;
	else if (has_idx)
		size = IND_SIZE;
	else
		size = DIR_SIZE;
	if (type == PARAM_REGISTER)
		v = mem_read_byte(vm, p->pc + *off);
	else
		v = mem_read_n(vm, p->pc + *off, size);
	*off += size;
	return (v);
}

static void	decode_one_type(int op, unsigned char acb, int i, int *type)
{
	if (g_op_tab[op].has_pcode)
		*type = code_to_type((acb >> (6 - i * 2)) & 0x3);
	else
		*type = PARAM_DIRECT;
}

int	decode_args(t_vm *vm, t_proc *p, int types[MAX_ARGS_NUMBER],
		int values[MAX_ARGS_NUMBER])
{
	int				op;
	unsigned char	acb;
	int				off;
	int				i;

	op = p->pending_op;
	acb = 0;
	off = 1;
	if (g_op_tab[op].has_pcode)
	{
		acb = (unsigned char)mem_read_byte(vm, p->pc + 1);
		off = 2;
	}
	i = 0;
	while (i < g_op_tab[op].nb_params)
	{
		decode_one_type(op, acb, i, &types[i]);
		if (types[i] == PARAM_UNKNOWN)
			return (-1);
		values[i] = read_one_arg(vm, p, &off, types[i]);
		i++;
	}
	return (off);
}
