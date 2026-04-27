/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   errors.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amert <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 16:00:00 by amert             #+#    #+#             */
/*   Updated: 2026/04/27 16:00:00 by amert            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "asm.h"

void	asm_error(t_asm *a, const char *msg)
{
	ft_putstr_fd("Error", 2);
	if (a)
	{
		ft_putstr_fd(" line ", 2);
		ft_putnbr_fd(a->line, 2);
	}
	ft_putstr_fd(": ", 2);
	ft_putstr_fd((char *)msg, 2);
	ft_putchar_fd('\n', 2);
	if (a)
		free_asm(a);
	exit(1);
}

static void	free_args(t_arg *args, int nb)
{
	int	i;

	i = 0;
	while (i < nb)
	{
		if (args[i].label)
			free(args[i].label);
		i++;
	}
}

static void	free_instrs(t_instr *in)
{
	t_instr	*next;

	while (in)
	{
		next = in->next;
		free_args(in->args, in->nb_args);
		free(in);
		in = next;
	}
}

static void	free_labels(t_label *l)
{
	t_label	*next;

	while (l)
	{
		next = l->next;
		free(l->name);
		free(l);
		l = next;
	}
}

void	free_asm(t_asm *a)
{
	if (a->src)
		free(a->src);
	free_instrs(a->instrs);
	free_labels(a->labels);
	a->src = NULL;
	a->instrs = NULL;
	a->labels = NULL;
}
