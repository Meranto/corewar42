/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_more.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amert <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 16:00:00 by amert             #+#    #+#             */
/*   Updated: 2026/04/27 16:00:00 by amert            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "asm.h"

int	parse_int(t_asm *a)
{
	int	sign;
	int	v;

	sign = 1;
	if (a->src[a->pos] == '-')
	{
		sign = -1;
		a->pos++;
	}
	else if (a->src[a->pos] == '+')
		a->pos++;
	if (!ft_isdigit(a->src[a->pos]))
		asm_error(a, "expected number");
	v = 0;
	while (ft_isdigit(a->src[a->pos]))
	{
		v = v * 10 + a->src[a->pos] - '0';
		a->pos++;
	}
	return (sign * v);
}

char	*read_string_literal(t_asm *a)
{
	int		start;
	int		len;
	char	*out;

	if (a->src[a->pos] != '"')
		asm_error(a, "expected string");
	a->pos++;
	start = a->pos;
	while (a->src[a->pos] && a->src[a->pos] != '"')
	{
		if (a->src[a->pos] == '\n')
			a->line++;
		a->pos++;
	}
	if (a->src[a->pos] != '"')
		asm_error(a, "unterminated string");
	len = a->pos - start;
	out = malloc(len + 1);
	if (!out)
		asm_error(a, "out of memory");
	ft_memcpy(out, a->src + start, len);
	out[len] = '\0';
	a->pos++;
	return (out);
}
