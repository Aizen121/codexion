# ************************************************************************** #
#                                                                            #
#                                                        :::      ::::::::  #
#   Makefile                                          :+:      :+:    :+:  #
#                                                    +:+ +:+         +:+    #
#   By: amaazouz <amaazouz@student.42.fr>          +#+  +:+       +#+      #
#                                                +#+#+#+#+#+   +#+         #
#   Created: 2026/07/16 12:00:00 by amaazouz          #+#    #+#           #
#   Updated: 2026/07/16 12:00:00 by amaazouz         ###   ########.fr     #
#                                                                           #
# ************************************************************************** #

NAME		= codexion

CC			= cc
CFLAGS		= -Wall -Wextra -Werror -pthread

SRC			=	main.c \
				init.c \
				parsing.c \
				coders.c \
				coders_utils.c \
				dongle.c \
				dongle_utils.c \
				dongle_scheduler.c \
				monitor.c \
				monitor_utils.c \
				heap.c \
				heap_utils.c \
				utils.c

OBJ			= $(SRC:.c=.o)

%.o: %.c codexion.h
	$(CC) $(CFLAGS) -c $< -o $@

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME)

all: $(NAME)

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
