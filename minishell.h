/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 14:23:04 by mausperg          #+#    #+#             */
/*   Updated: 2025/07/10 16:34:57 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include <limits.h>    // for limit macros
# include <stdbool.h>   // for bool
# include <stdio.h>     // for printf
# include <stdlib.h>    // for malloc, free
# include <sys/types.h> // for u_int32_t
# include <unistd.h>    // for write
# include <stdint.h>	// for UINT32_MAX
# include "./libft/libft.h"

typedef u_int32_t gc_context;

enum GC_CONTEXT 
{
	PARSING,
	TOKEN,
	AST,
	ENV
}; 


struct ast
{
	u_int32_t	type;
	char		*value;
	void		*left;
	void		*right;
};


#endif