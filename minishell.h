/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 14:23:04 by mausperg          #+#    #+#             */
/*   Updated: 2025/07/11 12:17:20 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include "./libft/libft.h"
# include <limits.h>    // for limit macros
# include <stdbool.h>   // for bool
# include <stdint.h>    // for UINT32_MAX
# include <stdio.h>     // for printf
# include <stdlib.h>    // for malloc, free
# include <sys/types.h> // for u_int32_t
# include <unistd.h>    // for write

typedef u_int32_t	t_gc_context;
typedef u_int32_t	t_operator;

enum				e_gc_context
{
	PARSING,
	TOKEN,
	AST,
	ENV,
	GC_CONTEXT_COUNT
};

// enum				e_operator
// {
// 	INPUT_REDIR,	// <
// 	OUTPUT_REDIR,	// >
// 	APPEND_REDIR,	// >>
// 	HERE_DOC,		// <<
// 	PIPE,			// |
// 	COMMAND,		// echo
// 	ARG,			// "Hallo Welt!"
// 	EOS				// end of struct
// };

// struct				s_ast
// {
// 	t_operator		type;
// 	char			*value;
// 	void			*left;
// 	void			*right;
// };

/////////////////////////////////__parsing__////////////////////////////////////

////////////////////////////////__execution__///////////////////////////////////

/////////////////////////////////__builtins__///////////////////////////////////

//////////////////////////////////__utils__/////////////////////////////////////
// Garbage Colector
void				*gc_malloc(size_t size, t_gc_context context);
void				gc_free_all(void);
void				gc_free_context(t_gc_context context);
void				gc_free_one(void *ptr, t_gc_context context);

// Error Handler
void				error_exit(char *error_massage, int error_code);

#endif