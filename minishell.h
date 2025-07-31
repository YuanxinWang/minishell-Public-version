/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 14:23:04 by mausperg          #+#    #+#             */
/*   Updated: 2025/07/31 18:05:22 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include "./libft/libft.h"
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
	bool	skip_redir_out;
	bool	skip_redir_in;
}						t_global;

typedef struct s_idx
{
	int	i;
	int	j;
}	t_idx;

/////////////////////////////////__parsing__////////////////////////////////////
char	*take_user_input(char *promt);

bool	ft_isspace(char c);
bool	is_special_char(char c);
bool	have_leftovers(char **line, int j);
bool	is_rdrct(t_token_type t);

void	split_leftovers(char **line, int *i, int *j, t_list **head);
int		case_split_by_blank(char **line, int *i, int *j, t_list **head);
int		case_split_by_rdrct(char **line, int *i, int *j, t_list **head);
int		case_split_by_pipe(char **line, int *i, int *j, t_list **head);
int		case_splits(char **line, int *i, int *j, t_list **head);

void	track_quote_status(int *quote_flag, char *quote_type, char c, int *j);
void	add_to_inputlist(t_list **head, char **line, int start, int len);
void	loop_to_break_points(char **line, t_idx *idx, t_quote *quote,
			t_list **head);
t_list	*split_input(char **line);

int		judge_type(char *s);
void	str_to_struct(t_token *token_arg, t_list *arg);
t_token	*token_argument(t_list **arg);

int		handle_rdrct(t_token *arg, int i, int end_idx, int *count);
int		rect_to_right(t_token *arg, int beg_idx, int end_idx, int count_right);
int		case_pipe(t_token *arg, int end_idx, int count);
int		case_rdrct(t_token *arg, int end_idx, int count);
int		order_the_tree(t_token *arg, int end_idx, int count);
int		count_in_main(t_token *arg);
int		build_ast(t_token *arg, t_sh_prompt *prompt, int priority, t_idx idx);
int		build_right(t_token *arg, t_sh_prompt *prompt, int priority, t_idx idx);

t_sh_prompt	*from_input_to_ast(char *prompt);

////////////////////////////////__execution__///////////////////////////////////
void		execute(t_global *global, t_sh_prompt *sh_promt);
int			exec_cmd(t_global *global, t_sh_prompt *sh_promt);
int			traverse_ast(t_global *global, t_sh_prompt *node);
int			create_pipe(t_global *global, t_sh_prompt *node);
int			create_input_redir(t_global *global, t_sh_prompt *node);
int			create_output_redir(t_global *global, t_sh_prompt *node);
int			create_append_redir(t_global *global, t_sh_prompt *node);
int			create_heredoc(t_global *global, t_sh_prompt *node);
int			create_redir(t_global *global, t_sh_prompt *node, int src_fd, int dst_fd);
bool		is_builtin(t_sh_prompt *node);
int			exec_builtin(t_global *global, t_sh_prompt *node);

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
void		print_error(char *command, char *error_massage, int error_code);
void		error_exit(char *command, char *error_massage, int error_code);
void		clean_exit(int exit_code);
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
void		signal_init(void);
void		signal_ignore(void);
void		signal_default(void);

// Expand Handler
void		expand_arg(t_global *global, char **arg, t_gc_context context);
bool		expand_quote(t_global *global, char **str, t_gc_context context);
void		expand_env(t_global *global, char **str, t_gc_context context);
char		**split_by_qoute(char *input, bool *expand, t_gc_context context);
bool		is_env(char *str);
char 		*expand_env_to_value(t_global *global, char *split, t_gc_context context);


#endif