/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   garbage_collector.h                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/22 10:23:33 by mausperg          #+#    #+#             */
/*   Updated: 2025/08/05 16:40:17 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GARBAGE_COLLECTOR_H
# define GARBAGE_COLLECTOR_H

# include <stdio.h>
// printf, perror
# include <unistd.h>
// write, read, close, unlink, access, chdir, fork, execve, dup, dup2, pipe,
// getcwd, isatty, ttyname, ttyslot
# include <stdlib.h>
// malloc, free, exit, getenv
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
# include <string.h>

typedef struct s_list
{
	void			*content;
	struct s_list	*next;
}	t_list;

typedef enum e_gc_context
{
	PARSING,
	TOKEN,
	AST,
	EXEC,
	EXEC_CMD,
	CREATE_HEREDOC,
	ERROR,
	ENV,
	INIT_ENV,
	FIND_ENV,
	GETENV_ARRAY,
	GETENV,
	SETENV,
	UNSETENV,
	UPDATE_PWD_ENV,
	GET_PATH,
	EXIT_BUILTIN,
	CD_BUILTIN,
	EXPORT_BUILTIN,
	UNSET_BUILTIN,
	ENV_BUILTIN,
	UPDATE_ENV_SHLVL,
	EXPAND_QUOTE,
	EXPAND_ENV,
	EXTRACT_EXPANDABLE_SUBSTR,
	EXPAND_ARG,
	GC_CONTEXT_COUNT
}	t_gc_context;

// Garbage Colector
void		*gc_malloc(size_t size, t_gc_context context);
void		gc_free_all(void);
void		gc_free_context(t_gc_context context);
void		gc_free(void *ptr);

// Utils
t_list		*gc_lstnew(void *content);

#endif