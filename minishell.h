/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/31 18:05:22 by mausperg          #+#    #+#             */
/*   Updated: 2025/08/08 15:26:29 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include "./libft/libft.h"
# include "./get_next_line/get_next_line.h"
# include <stdio.h>
// printf, perror
# include <fcntl.h>
// open
# include <unistd.h>
// write, read, close, unlink, access, chdir, fork, execve, dup, dup2, pipe,
// getcwd, isatty, ttyname, ttyslot
# include <stdlib.h>
// malloc, free, exit, getenv
# include <string.h>
// sterror
# include <dirent.h>
// opendir, closedir, readdir
# include <signal.h>
// kill, sigacation, sigaddset, sigemptyset, signal
# include <termios.h>
// tcgetattr, tcsetattr
# include <termcap.h>
// tgetent, tgetflag, tgetnum, tgetstr, tgoto, tputs
# include <sys/wait.h>
// wait, wait3, wait4, waitpid
# include <sys/stat.h>
// stat, fstat, lstat
# include <sys/ioctl.h>
// ioctl
# include <readline/readline.h>
// readline, rl_on_new_line, rl_replace_line, rl_redisplay
# include <readline/history.h>
// add_history, rl_clear_history
# include <limits.h>
// INT_FAST32_MAX
# include <stdbool.h>
// bool
# include <stdint.h> 
// u_int32_t
# include <sys/types.h>
// pid_t
# include <errno.h>
// errono

# ifndef SYNTAX_ERROR
#  define SYNTAX_ERROR 2
# endif

# ifndef SIGQUIT_EXIT_CODE
#  define SIGQUIT_EXIT_CODE 131
# endif

extern volatile sig_atomic_t	g_is_signal_received;

typedef enum e_token_type
{
	WORD,
	PIPE_TOKEN,
	REDIRECT_IN,
	REDIRECT_OUT,
	APPEND,
	HERE_DOC_TOKEN
}	t_token_type;

typedef enum e_operator
{
	COMMAND,
	PIPE,			// |
	INPUT_REDIR,	// <
	OUTPUT_REDIR,	// >
	APPEND_REDIR,	// >>
	HERE_DOC		// <<
}	t_operator;

typedef enum e_search_result
{
	ERROR_CASE,
	NOT_FOUND,
	FOUND
}	t_search_result;

typedef struct s_token
{
	t_token_type	type;
	char			*content;
	int				prio;
}	t_token;

typedef struct s_quote
{
	char	type; // ' or "
	int		flag; // even: closed, odd: open
}	t_quote;

typedef struct s_shell_prompt
{
	t_operator					type;
	char						**arg;
	struct s_shell_prompt		*left;
	struct s_shell_prompt		*right;
}	t_sh_prompt;

typedef struct s_global
{
	int		exit_code;
	bool	is_child;
}						t_global;

typedef struct s_idx
{
	int	i;
	int	j;
	int	k;
}	t_idx;

///////////////////////////////////__main__/////////////////////////////////////
t_global	*global_holder(void);

/////////////////////////////////__parsing__////////////////////////////////////
// take user input
char		*take_user_input(char *promt);

// helper functions
bool		ft_isspace(char c);
bool		is_special_char(char c);
bool		have_leftovers(char **line, int j);
bool		is_rdrct(t_token_type t);

// handle different specific split cases during the splitting process
void		split_leftovers(char **line, int *i, int *j, t_list **head);
int			case_split_by_blank(char **line, int *i, int *j, t_list **head);
int			case_split_by_rdrct(char **line, int *i, int *j, t_list **head);
int			case_split_by_pipe(char **line, int *i, int *j, t_list **head);
int			case_splits(char **line, int *i, int *j, t_list **head);

// spilt input from user input into a list of strings
int			track_quote_status(int *quote_flag, char *quote_type,
				char c, int *j);
void		add_to_inputlist(t_list **head, char **line, int start, int len);
void		loop_to_break_points(char **line, t_idx *idx, t_quote *quote,
				t_list **head);
t_list		*split_input(char **line);

// transform the list of strings into a array of tokens
int			judge_type(char *s);
int			str_to_struct(t_token *token_arg, t_list *arg);
t_token		*token_argument(t_list **arg);

// recognize the tokens priorities, according to the ast tree structure
int			handle_rdrct(t_token *arg, int i, int end_idx, int *count);
int			case_pipe(t_token *arg, int beg_idx, int end_idx, int count);
int			case_rdrct(t_token *arg, int beg_idx, int end_idx, int count);
int			order_the_tree(t_token *arg, int beg_idx, int end_idx, int count);

// handle different ast types during the building process
int			ast_hdl_pipe_right(t_token *arg, t_sh_prompt **prompt,
				int prio, t_idx idx);
int			ast_hdl_rdrct(t_token *arg, t_sh_prompt **prompt, int i);
int			count_command_arg(t_token *arg, t_idx idx);
int			ast_hdl_command(t_token *arg, t_sh_prompt **prompt, t_idx idx);
int			ast_hdl_sections(t_token *arg, t_sh_prompt *prompt, int i);

// build the ast tree
int			build_left(t_token *arg, t_sh_prompt *prompt,
				int priority, t_idx idx);
int			build_right(t_token *arg, t_sh_prompt *prompt,
				int priority, t_idx idx);
int			build_special_char(t_token *arg, t_sh_prompt *prompt,
				int priority, t_idx idx);
int			build_ast(t_token *arg, t_sh_prompt *prompt,
				int priority, t_idx idx);
int			syntax_pipe_left(t_sh_prompt *prompt);

t_token		*from_input_to_token(char *prompt);
t_sh_prompt	*from_input_to_ast(char *prompt);
int			count_token(t_token *arg);

////////////////////////////////__execution__///////////////////////////////////
void		execute(t_sh_prompt *sh_promt);
int			traverse_ast(t_sh_prompt *node);
int			traverse_ast_pre_process(t_sh_prompt *node);
int			exec_cmd(t_sh_prompt *sh_promt);
int			create_pipe(t_sh_prompt *node);
int			create_input_redir(t_sh_prompt *node);
int			create_output_redir(t_sh_prompt *node);
int			create_append_redir(t_sh_prompt *node);
int			create_heredoc(t_sh_prompt *node, bool pre_process);
int			create_redir(t_sh_prompt *node, int src_fd, int dst_fd);
bool		is_builtin(t_sh_prompt *node);
int			exec_builtin(t_sh_prompt *node);

/////////////////////////////////__builtins__///////////////////////////////////
int			exit_builtin(char **arg);
int			echo_builtin(char **arg);
int			pwd_builtin(void);
int			cd_builtin(char **arg);
int			env_builtin(void);
int			export_builtin(char **arg);
int			unset_builtin(char **arg);

//////////////////////////////////__utils__/////////////////////////////////////
// Garbage Colector
void		*gc_malloc(size_t size, t_gc_context context);
void		gc_free_all(void);
void		gc_free_context(t_gc_context context);
void		gc_free_one(void *ptr, t_gc_context context);

// Error Handler
void		print_error(char *command, char *error_massage);
void		error_exit(char *command, char *error_massage, int error_code);
void		clean_exit(long exit_code);
void		syntax_error(char *token);

// ENV Handler
t_list		**env_holder(void);
void		init_env(char **env);
char		**split_env(char *env, t_gc_context context);
t_list		*find_env(const char *name);
char		**ft_getenv_array(bool skip_emty_env, t_gc_context context);
char		*ft_getenv(const char *name, t_gc_context context);
void		ft_setenv(const char *name, const char *value, int overwrite);
int			ft_unsetenv(const char *name);
void		update_env_shell_level(void);
void		update_pwd_env(void);

// Signal Handler
void		init_signal(void);
void		signal_ignore(void);
void		signal_default(void);
void		heredoc_signal(void);

// Expand Handler
void		expand_arg(char ***arg, t_gc_context context);
char		*expand_env(char *str, t_gc_context context);
char		**split_by_qoute(char *input, t_gc_context context);
bool		is_env(char *str);
char 		*expand_env_to_value(char *split, t_gc_context context);

// Utils
void		ft_array_copy(char **dst, char **src, t_gc_context context);
char		**split_by_whitspaces(char const *s, t_gc_context context);
char		**ft_array_join(char **ptr1, char **ptr2, t_gc_context context);

#endif