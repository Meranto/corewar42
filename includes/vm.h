/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vm.h                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amert <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 16:00:00 by amert             #+#    #+#             */
/*   Updated: 2026/04/27 16:00:00 by amert            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef VM_H
# define VM_H

# include "../op.h"
# include "../libft/libft.h"
# include <fcntl.h>
# include <stdio.h>

typedef struct s_champ
{
	int				number;
	int				size;
	char			name[PROG_NAME_LENGTH + 1];
	char			comment[COMMENT_LENGTH + 1];
	char			*path;
	unsigned char	*body;
	int				start_addr;
	int				alive_count;
	int				last_live_cycle;
}	t_champ;

typedef struct s_proc
{
	long			pid;
	int				owner;
	int				pc;
	int				regs[REG_NUMBER + 1];
	int				carry;
	int				wait_cycles;
	int				pending_op;
	int				last_live_cycle;
	struct s_proc	*next;
}	t_proc;

typedef struct s_vm
{
	unsigned char	mem[MEM_SIZE];
	t_champ			champs[MAX_PLAYERS];
	int				nb_champs;
	t_proc			*procs;
	long			next_pid;
	long			cycle;
	int				cycle_to_die;
	int				cycles_since_check;
	int				live_since_check;
	int				checks_without_decrease;
	int				dump_cycle;
	int				do_dump;
	int				last_alive_player;
}	t_vm;

void	vm_error(const char *msg);
void	parse_args(t_vm *vm, int argc, char **argv);
int		load_champion(t_vm *vm, t_champ *c, const char *path);
void	init_memory(t_vm *vm);
void	run_game(t_vm *vm);
int		check_cycle(t_vm *vm);
void	dump_memory(t_vm *vm);

t_proc	*new_proc(t_vm *vm, int pc, int owner);
void	add_proc(t_vm *vm, t_proc *p);
void	free_procs(t_vm *vm);

int		mem_read_byte(t_vm *vm, int addr);
int		mem_read_n(t_vm *vm, int addr, int n);
void	mem_write_n(t_vm *vm, int addr, int value, int n);
int		resolve_value(t_vm *vm, t_proc *p, int type, int raw);
int		resolve_long(t_vm *vm, t_proc *p, int type, int raw);

int		read_arg(t_vm *vm, t_proc *p, int *off, int type);
int		exec_instr(t_vm *vm, t_proc *p);
int		decode_args(t_vm *vm, t_proc *p, int types[MAX_ARGS_NUMBER],
			int values[MAX_ARGS_NUMBER]);
int		validate_types(int op, int types[MAX_ARGS_NUMBER]);

void	op_live(t_vm *vm, t_proc *p, int v[]);
void	op_ld(t_vm *vm, t_proc *p, int t[], int v[]);
void	op_st(t_vm *vm, t_proc *p, int t[], int v[]);
void	op_add(t_vm *vm, t_proc *p, int v[]);
void	op_sub(t_vm *vm, t_proc *p, int v[]);
void	op_and(t_vm *vm, t_proc *p, int t[], int v[]);
void	op_or(t_vm *vm, t_proc *p, int t[], int v[]);
void	op_xor(t_vm *vm, t_proc *p, int t[], int v[]);
void	op_zjmp(t_vm *vm, t_proc *p, int v[]);
void	op_ldi(t_vm *vm, t_proc *p, int t[], int v[]);
void	op_sti(t_vm *vm, t_proc *p, int t[], int v[]);
void	op_fork(t_vm *vm, t_proc *p, int v[]);
void	op_lld(t_vm *vm, t_proc *p, int t[], int v[]);
void	op_lldi(t_vm *vm, t_proc *p, int t[], int v[]);
void	op_lfork(t_vm *vm, t_proc *p, int v[]);
void	op_aff(t_vm *vm, t_proc *p, int v[]);

void	announce_winner(t_vm *vm);

#endif
