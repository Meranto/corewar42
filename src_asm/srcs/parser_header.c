/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_header.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amert <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 16:00:00 by amert             #+#    #+#             */
/*   Updated: 2026/04/27 16:00:00 by amert            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "asm.h"

void	parse_header_line(t_asm *a, const char *cmd, char *dst, int max)
{
	char	*str;
	int		len;

	(void)cmd;
	skip_blanks(a);
	str = read_string_literal(a);
	len = ft_strlen(str);
	if (len > max)
	{
		free(str);
		asm_error(a, "header field too long");
	}
	ft_memcpy(dst, str, len);
	dst[len] = '\0';
	free(str);
}
