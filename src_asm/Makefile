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

NAME		= ../asm
CC			= gcc
CFLAGS		= -Wall -Wextra -Werror
INC			= -I../includes -I../libft

LIBFT		= ../libft/libft.a
SRCDIR		= srcs
OBJDIR		= objs

SRCS		= main.c \
			  read_source.c \
			  errors.c \
			  lexer.c \
			  lexer_more.c \
			  parser.c \
			  parser_header.c \
			  parser_instr.c \
			  parser_args.c \
			  op_lookup.c \
			  labels.c \
			  encoder.c \
			  encoder_args.c \
			  output.c

OBJS		= $(addprefix $(OBJDIR)/, $(SRCS:.c=.o))
OP_OBJ		= $(OBJDIR)/op.o

all: $(NAME)

$(NAME): $(OBJS) $(OP_OBJ) $(LIBFT)
	$(CC) $(CFLAGS) $(OBJS) $(OP_OBJ) $(LIBFT) -o $(NAME)

$(OBJDIR)/%.o: $(SRCDIR)/%.c
	@mkdir -p $(OBJDIR)
	$(CC) $(CFLAGS) $(INC) -c $< -o $@

$(OP_OBJ): ../op.c
	@mkdir -p $(OBJDIR)
	$(CC) $(CFLAGS) $(INC) -c $< -o $@

$(LIBFT):
	$(MAKE) -C ../libft

clean:
	rm -rf $(OBJDIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
