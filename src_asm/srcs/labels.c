/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   labels.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amert <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 16:00:00 by amert             #+#    #+#             */
/*   Updated: 2026/04/27 16:00:00 by amert            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "asm.h"

static void	add_label(t_asm *a, char *name, int offset)
{
	t_label	*node;
	t_label	*it;

	node = malloc(sizeof(t_label));
	if (!node)
		asm_error(a, "out of memory");
	node->name = name;
	node->offset = offset;
	node->next = NULL;
	if (!a->labels)
		a->labels = node;
	else
	{
		it = a->labels;
		while (it->next)
			it = it->next;
		it->next = node;
	}
}

void	register_label(t_asm *a, char *name, int offset)
{
	t_label	*it;

	it = a->labels;
	while (it)
	{
		if (!ft_strncmp(it->name, name, ft_strlen(name) + 1))
		{
			free(name);
			asm_error(a, "duplicate label");
		}
		it = it->next;
	}
	add_label(a, name, offset);
}

int	find_label_offset(t_asm *a, const char *name, int *out)
{
	t_label	*it;

	it = a->labels;
	while (it)
	{
		if (!ft_strncmp(it->name, name, ft_strlen(name) + 1)
			&& ft_strlen(it->name) == ft_strlen(name))
		{
			*out = it->offset;
			return (1);
		}
		it = it->next;
	}
	return (0);
}
