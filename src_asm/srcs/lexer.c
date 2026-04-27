/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amert <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 16:00:00 by amert             #+#    #+#             */
/*   Updated: 2026/04/27 16:00:00 by amert            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "asm.h"

void	skip_to_eol(t_asm *a)
{
	while (a->src[a->pos] && a->src[a->pos] != '\n')
		a->pos++;
}

void	skip_blanks(t_asm *a)
{
	char	c;

	while (a->src[a->pos])
	{
		c = a->src[a->pos];
		if (c == COMMENT_CHAR)
			skip_to_eol(a);
		else if (c == '\n')
		{
			a->line++;
			a->pos++;
		}
		else if (c == ' ' || c == '\t' || c == '\r')
			a->pos++;
		else
			break ;
	}
}

int	is_label_char(char c)
{
	int	i;

	i = 0;
	while (LABEL_CHARS[i])
	{
		if (LABEL_CHARS[i] == c)
			return (1);
		i++;
	}
	return (0);
}

char	*read_token(t_asm *a)
{
	int		start;
	int		len;
	char	*out;
	char	c;

	start = a->pos;
	while (a->src[a->pos])
	{
		c = a->src[a->pos];
		if (c == ' ' || c == '\t' || c == '\n' || c == '\r')
			break ;
		if (c == SEPARATOR_CHAR || c == COMMENT_CHAR)
			break ;
		a->pos++;
	}
	len = a->pos - start;
	if (len == 0)
		return (NULL);
	out = malloc(len + 1);
	if (!out)
		asm_error(a, "out of memory");
	ft_memcpy(out, a->src + start, len);
	out[len] = '\0';
	return (out);
}

char	*read_label_chars(t_asm *a)
{
	int		start;
	int		len;
	char	*out;

	start = a->pos;
	while (a->src[a->pos] && is_label_char(a->src[a->pos]))
		a->pos++;
	len = a->pos - start;
	if (len == 0)
		return (NULL);
	out = malloc(len + 1);
	if (!out)
		asm_error(a, "out of memory");
	ft_memcpy(out, a->src + start, len);
	out[len] = '\0';
	return (out);
}
