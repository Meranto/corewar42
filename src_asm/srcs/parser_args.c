/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_args.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amert <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 16:00:00 by amert             #+#    #+#             */
/*   Updated: 2026/04/27 16:00:00 by amert            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "asm.h"

static void	parse_register(t_asm *a, t_arg *arg)
{
	a->pos++;
	arg->type = PARAM_REGISTER;
	arg->reg = parse_int(a);
	if (arg->reg < 1 || arg->reg > REG_NUMBER)
		asm_error(a, "invalid register");
}

static void	parse_direct(t_asm *a, t_arg *arg)
{
	a->pos++;
	arg->type = PARAM_DIRECT;
	if (a->src[a->pos] == LABEL_CHAR)
	{
		a->pos++;
		arg->label = read_label_chars(a);
		if (!arg->label)
			asm_error(a, "expected label name");
	}
	else
		arg->value = parse_int(a);
}

static void	parse_indirect_label(t_asm *a, t_arg *arg)
{
	a->pos++;
	arg->type = PARAM_INDIRECT;
	arg->label = read_label_chars(a);
	if (!arg->label)
		asm_error(a, "expected label name");
}

static void	check_arg_type(t_asm *a, t_instr *in, int idx)
{
	int	allowed;
	int	got;

	allowed = g_op_tab[in->opcode].param_types[idx];
	got = in->args[idx].type;
	if (!(allowed & got))
		asm_error(a, "invalid argument type");
}

void	parse_arg(t_asm *a, t_instr *in, int idx)
{
	t_arg	*arg;
	char	c;

	arg = &in->args[idx];
	arg->label = NULL;
	c = a->src[a->pos];
	if (c == 'r')
		parse_register(a, arg);
	else if (c == DIRECT_CHAR)
		parse_direct(a, arg);
	else if (c == LABEL_CHAR)
		parse_indirect_label(a, arg);
	else
	{
		arg->type = PARAM_INDIRECT;
		arg->value = parse_int(a);
	}
	check_arg_type(a, in, idx);
}
