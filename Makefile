CC			=	cc
CFLAGS		=	-Wall -Werror -Wextra -g
#CFLAGS		+=  -g -fsanitize=thread
#CFLAGS		+=  -g -fsanitize=address

NAME		=	minishell


VPATH		=	./parsing:./execution:./utils:./builtins

SRCS		=	minishell.c \
				execution/execute.c	\
				execution/exec_cmd.c	\
				execution/exec_pipe.c	\
				execution/exec_redir.c	\
				execution/exec_builtin.c \
				builtins/exit_builtin.c	\
				builtins/echo_builtin.c \
				builtins/pwd_builtin.c	\
				builtins/cd_builtin.c	\
				utils/garbage_collector.c \
				utils/error_handler.c \
        split_input.c \
				split_helping_functions.c \
				split_cases.c \
				take_input.c

LIB			=	./libft/libft.a \

LIB_DIR		=	./libft

OBJ_DIR		=	objects/
OBJS		=	$(addprefix $(OBJ_DIR), $(SRCS:.c=.o))


GREEN	= \033[32m
RESET	= \033[0m

all: $(NAME)

$(NAME): $(LIB) $(OBJ_DIR) $(OBJS)
		 @$(CC) $(CFLAGS) $(OBJS) -o $(NAME) -L. $(LIB) -lreadline
		 @echo "$(GREEN)✅ $(NAME) created!$(RESET)"

# Lib
$(LIB):
		make -C $(LIB_DIR) bonus

$(OBJ_DIR):
		@mkdir $(OBJ_DIR)
		@mkdir $(OBJ_DIR)/utils
		@mkdir $(OBJ_DIR)/builtins
		@mkdir $(OBJ_DIR)/execution

$(OBJ_DIR)%.o: %.c
		$(CC) $(CFLAGS) -c $< -o $@

# Clean up
clean:
		@rm -fr $(OBJ_DIR)
		@make -C $(LIB_DIR) clean
		@echo "$(GREEN)$(NAME): clean executed!$(RESET)"

fclean: clean
		@rm -f $(NAME) $(NAME_BONUS)
		@make -C $(LIB_DIR) fclean
		@echo "$(GREEN)$(NAME): fclean executed!$(RESET)"

re: fclean all

.PHONY: all clean fclean re