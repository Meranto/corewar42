# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: amert <marvin@42.fr>                       +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/04/27 16:00:00 by amert           #+#    #+#                #
#    Updated: 2026/04/27 16:00:00 by amert          ###   ########.fr          #
#                                                                              #
# **************************************************************************** #

ASM			= asm
COREWAR		= corewar

LIBFT_DIR	= libft
ASM_DIR		= src_asm
VM_DIR		= src_vm

all: $(ASM) $(COREWAR)

$(ASM): libft
	$(MAKE) -C $(ASM_DIR)

$(COREWAR): libft
	$(MAKE) -C $(VM_DIR)

libft:
	$(MAKE) -C $(LIBFT_DIR)

clean:
	$(MAKE) -C $(LIBFT_DIR) clean
	$(MAKE) -C $(ASM_DIR) clean
	$(MAKE) -C $(VM_DIR) clean

fclean: clean
	$(MAKE) -C $(LIBFT_DIR) fclean
	$(MAKE) -C $(ASM_DIR) fclean
	$(MAKE) -C $(VM_DIR) fclean
	rm -f $(ASM) $(COREWAR)

re: fclean all

.PHONY: all libft $(ASM) $(COREWAR) clean fclean re
