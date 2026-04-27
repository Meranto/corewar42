/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   asm.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amert <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 16:00:00 by amert             #+#    #+#             */
/*   Updated: 2026/04/27 16:00:00 by amert            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ASM_H
# define ASM_H

# include "../op.h"
# include "../libft/libft.h"
# include <fcntl.h>
# include <stdio.h>

typedef struct s_arg
{
	int				type;
	int				reg;
	int				value;
	char			*label;
}	t_arg;

typedef struct s_instr
{
	int				opcode;
	int				nb_args;
	t_arg			args[MAX_ARGS_NUMBER];
	int				offset;
	int				size;
	struct s_instr	*next;
}	t_instr;

typedef struct s_label
{
	char			*name;
	int				offset;
	struct s_label	*next;
}	t_label;

typedef struct s_asm
{
	char	*src;
	int		pos;
	int		line;
	char	prog_name[PROG_NAME_LENGTH + 1];
	char	comment[COMMENT_LENGTH + 1];
	int		got_name;
	int		got_comment;
	t_instr	*instrs;
	t_label	*labels;
	int		total_size;
}	t_asm;

void	asm_error(t_asm *a, const char *msg);
char	*read_file(const char *path);
char	*replace_extension(const char *path);

void	skip_blanks(t_asm *a);
void	skip_to_eol(t_asm *a);
int		is_label_char(char c);

void	parse_source(t_asm *a);
void	parse_header_line(t_asm *a, const char *cmd, char *dst, int max);
void	parse_instruction(t_asm *a, char *first_token);
char	*read_token(t_asm *a);
char	*read_label_chars(t_asm *a);
char	*read_string_literal(t_asm *a);
int		parse_int(t_asm *a);

int		find_op(const char *name);
int		instr_size(t_instr *in);
int		needs_acb(int opcode);
int		find_label_offset(t_asm *a, const char *name, int *out);
void	register_label(t_asm *a, char *name, int offset);
void	parse_arg(t_asm *a, t_instr *in, int idx);

void	encode_program(t_asm *a, unsigned char **out, int *size);
void	write_cor_file(t_asm *a, const char *path,
			unsigned char *body, int size);
void	free_asm(t_asm *a);

#endif
