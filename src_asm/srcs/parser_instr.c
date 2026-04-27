/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_instr.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amert <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 16:00:00 by amert             #+#    #+#             */
/*   Updated: 2026/04/27 16:00:00 by amert            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "asm.h"

static t_instr	*new_instr(t_asm *a, int opcode)
{
	t_instr	*in;

	in = malloc(sizeof(t_instr));
	if (!in)
		asm_error(a, "out of memory");
	ft_bzero(in, sizeof(t_instr));
	in->opcode = opcode;
	in->offset = a->total_size;
	return (in);
}

static void	append_instr(t_asm *a, t_instr *in)
{
	t_instr	*it;

	if (!a->instrs)
	{
		a->instrs = in;
		return ;
	}
	it = a->instrs;
	while (it->next)
		it = it->next;
	it->next = in;
}

static void	parse_args(t_asm *a, t_instr *in, int expected)
{
	int	i;

	i = 0;
	while (i < expected)
	{
		skip_blanks(a);
		parse_arg(a, in, i);
		i++;
		if (i < expected)
		{
			skip_blanks(a);
			if (a->src[a->pos] != SEPARATOR_CHAR)
				asm_error(a, "expected ','");
			a->pos++;
		}
	}
	in->nb_args = expected;
}

static void	skip_trailing(t_asm *a)
{
	while (a->src[a->pos] == ' ' || a->src[a->pos] == '\t'
		|| a->src[a->pos] == '\r')
		a->pos++;
	if (a->src[a->pos] == ';' || a->src[a->pos] == COMMENT_CHAR)
		while (a->src[a->pos] && a->src[a->pos] != '\n')
			a->pos++;
}

void	parse_instruction(t_asm *a, char *first_token)
{
	int		op;
	t_instr	*in;

	op = find_op(first_token);
	free(first_token);
	if (op < 0)
		asm_error(a, "unknown instruction");
	in = new_instr(a, op);
	parse_args(a, in, g_op_tab[op].nb_params);
	skip_trailing(a);
	in->size = instr_size(in);
	a->total_size += in->size;
	append_instr(a, in);
}
