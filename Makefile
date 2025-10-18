# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: yanzhao <marvin@42.fr>                     +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/07/20 23:27:53 by yanzhao           #+#    #+#              #
#    Updated: 2025/07/29 18:31:58 by yanzhao          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME=pipex

BONUS=pipex_bonus

CUR:=$(shell pwd)

SRCS_PATH=$(CUR)/srcs/

OBJS_PATH=$(CUR)/objs/

HEADER_PATH=$(CUR)/include/

LIBFT_PATH=$(CUR)/libft/

LIBFT_A=$(LIBFT_PATH)libft.a

SRC_FILES=main.c parse_cmd.c parse_cmd_utils.c execute_child.c parse_cmd_empty_space.c handle_errors.c free_utils.c waitpid_utils.c

SRC_BONUS_FILES=main_bonus.c parse_cmd.c parse_cmd_utils.c parse_cmd_empty_space.c execute_child_bonus.c execute_child_bonus_utils.c read_heredoc.c execute_child_heredoc_bonus.c free_utils.c waitpid_utils.c handle_errors.c handle_errors_bonus.c handle_errors.c get_next_line.c get_next_line_utils.c

SRCS=$(addprefix $(SRCS_PATH),$(SRC_FILES))

SRCS_BONUS=$(addprefix $(SRCS_PATH),$(SRC_BONUS_FILES))

OBJS=$(addprefix $(OBJS_PATH),$(SRC_FILES:.c=.o))

OBJS_BONUS=$(addprefix $(OBJS_PATH),$(SRC_BONUS_FILES:.c=.o))

DEPS=$(addprefix $(OBJS_PATH),$(SRC_FILES:.c=.d))

DEPS_BONUS=$(addprefix $(OBJS_PATH),$(SRC_BONUS_FILES:.c=.d))

CC=cc

CFLAGS=-Wall -Wextra -Werror

DEPFLAGS=-MMD -MP

all: init $(NAME)

bonus: $(BONUS)

-include $(DEPS) $(DEPS_BONUS)

init:
	@mkdir -p $(OBJS_PATH)

$(NAME):$(OBJS) $(LIBFT_A)
	@echo "generating object files + dependency files in root"
	@echo "generating pipex file in root"
	$(CC) $(CFLAGS) $^ -o $@ 

$(BONUS):$(OBJS_BONUS) $(LIBFT_A)
	@echo "generating object bonus files + dependency bonus files in root"
	@echo "generating pipex file in root"
	$(CC) $(CFLAGS) $^ -o $@

$(LIBFT_A):
	@echo "generating libft.a" 
	@$(MAKE) -C $(LIBFT_PATH)

$(OBJS_PATH)%.o:$(SRCS_PATH)%.c | init
	$(CC) $(CFLAGS) $(DEPFLAGS) -I$(HEADER_PATH) -I$(LIBFT_PATH) -c $< -o $@

clean:
	@echo "removing object files + dependency files in root"
	@rm -f $(OBJS) $(OBJS_BONUS) $(DEPS) $(DEPS_BONUS)
	@rm -rf $(OBJS_PATH)
	@$(MAKE) -C $(LIBFT_PATH) clean

fclean:clean
	@echo "removing $(NAME) $(BONUS) in root"
	@rm -f $(NAME) $(BONUS)
	@$(MAKE) -C $(LIBFT_PATH) fclean

re: fclean all

.PHONY:all clean fclean re bonus init
