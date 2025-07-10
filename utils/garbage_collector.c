/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   garbage_collector.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 15:51:00 by mausperg          #+#    #+#             */
/*   Updated: 2025/07/10 16:09:09 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static void gc_list()
{
	static struct list;

	return (&list);
}

void *gc_malloc(size_t size, gc_context context)
{
	
	malloc(size);
	return (NULL);
}

void gc_free(void *ptr)
{
}

void gc_free_context()
{
}

void gc_free_all()
{
	
}
