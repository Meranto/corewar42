/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   encoder.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amert <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 16:00:00 by amert             #+#    #+#             */
/*   Updated: 2026/04/27 16:00:00 by amert            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "asm.h"

void	write_be(unsigned char *dst, int value, int size);
int		encode_arg(t_asm *a, t_instr *in, int idx,
			unsigned char *dst);
int		type_to_code(int type);

static unsigned char	build_acb(t_instr *in)
{
	unsigned char	acb;
	int				i;

	acb = 0;
	i = 0;
	while (i < in->nb_args)
	{
		acb |= type_to_code(in->args[i].type) << (6 - i * 2);
		i++;
	}
	return (acb);
}

static int	encode_one(t_asm *a, t_instr *in, unsigned char *body)
{
	int	pos;
	int	i;

	pos = in->offset;
	body[pos++] = (unsigned char)in->opcode;
	if (g_op_tab[in->opcode].has_pcode)
		body[pos++] = build_acb(in);
	i = 0;
	while (i < in->nb_args)
	{
		pos += encode_arg(a, in, i, body + pos);
		i++;
	}
	return (pos);
}

void	encode_program(t_asm *a, unsigned char **out, int *size)
{
	unsigned char	*body;
	t_instr			*it;

	*size = a->total_size;
	if (*size == 0)
	{
		*out = NULL;
		return ;
	}
	body = malloc(*size);
	if (!body)
		asm_error(a, "out of memory");
	ft_bzero(body, *size);
	it = a->instrs;
	while (it)
	{
		encode_one(a, it, body);
		it = it->next;
	}
	*out = body;
}
