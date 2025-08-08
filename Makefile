CC			=	cc
CFLAGS		=	-Wall -Werror -Wextra -g
#CFLAGS		+=  -g -fsanitize=thread 
#CFLAGS		+=  -g -fsanitize=address

NAME		=	minishell


VPATH		=	./parsing:./execution:./utils:./builtins

SRCS		=	minishell.c							\
				execute.c							\
				exec_cmd.c							\
				exec_pipe.c							\
				exec_redir.c						\
				exec_builtin.c						\
				exec_heredoc.c						\
				exit_builtin.c						\
				echo_builtin.c						\
				pwd_builtin.c						\
				cd_builtin.c						\
				env_builtin.c						\
				export_builtin.c					\
				unset_builtin.c						\
				env_handler.c						\
				env_utils.c							\
				expand_handler.c					\
				expand_quote_utils.c				\
				expand_env_utils.c					\
				error_handler.c						\
				signal_handler.c					\
				signal_heredoc_handler.c			\
        		split_input.c						\
				split_cases.c						\
				take_input.c            			\
        		ast_mark_order.c       				\
				ast_build_tree.c					\
				ast_build_sections.c				\
        		bool_helping_functions.c 			\
        		token.c								\
				utils.c								\
				from_input_to_ast.c

LIB			=	./libft/libft.a

LIB_DIR		=	./libft

OBJ_DIR		=	objects/
OBJS		=	$(addprefix $(OBJ_DIR), $(SRCS:.c=.o))


GREEN	= \033[32m
RESET	= \033[0m

all: $(NAME)

$(NAME): $(LIB) $(OBJ_DIR) $(OBJS) gnl
		 @$(CC) $(CFLAGS) $(OBJS) -o $(NAME) -L. $(LIB) ./get_next_line/get_next_line.a -lreadline
		 @echo "$(GREEN)✅ $(NAME) created!$(RESET)"


#get_next_line
gnl:
	make -C ./get_next_line

# Lib
$(LIB):
		make -C $(LIB_DIR) bonus

$(OBJ_DIR):
		@mkdir $(OBJ_DIR)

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