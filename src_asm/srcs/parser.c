/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amert <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 16:00:00 by amert             #+#    #+#             */
/*   Updated: 2026/04/27 16:00:00 by amert            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "asm.h"

static int	starts_with(const char *s, const char *prefix)
{
	int	i;

	i = 0;
	while (prefix[i])
	{
		if (s[i] != prefix[i])
			return (0);
		i++;
	}
	return (1);
}

static void	parse_directive(t_asm *a)
{
	if (starts_with(a->src + a->pos, NAME_CMD_STRING))
	{
		a->pos += ft_strlen(NAME_CMD_STRING);
		if (a->got_name)
			asm_error(a, "duplicate .name");
		parse_header_line(a, NAME_CMD_STRING, a->prog_name, PROG_NAME_LENGTH);
		a->got_name = 1;
	}
	else if (starts_with(a->src + a->pos, COMMENT_CMD_STRING))
	{
		a->pos += ft_strlen(COMMENT_CMD_STRING);
		if (a->got_comment)
			asm_error(a, "duplicate .comment");
		parse_header_line(a, COMMENT_CMD_STRING, a->comment, COMMENT_LENGTH);
		a->got_comment = 1;
	}
	else
		asm_error(a, "unknown directive");
}

static void	parse_label_or_op(t_asm *a)
{
	char	*tok;

	tok = read_label_chars(a);
	if (!tok)
		asm_error(a, "unexpected character");
	if (a->src[a->pos] == LABEL_CHAR)
	{
		a->pos++;
		register_label(a, tok, a->total_size);
		return ;
	}
	parse_instruction(a, tok);
}

void	parse_source(t_asm *a)
{
	a->line = 1;
	a->total_size = 0;
	while (a->src[a->pos])
	{
		skip_blanks(a);
		if (!a->src[a->pos])
			break ;
		if (a->src[a->pos] == '.')
			parse_directive(a);
		else
			parse_label_or_op(a);
	}
	if (!a->got_name)
		asm_error(a, "missing .name");
}
