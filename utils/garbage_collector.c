/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   garbage_collector.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 15:51:00 by mausperg          #+#    #+#             */
/*   Updated: 2025/07/21 12:35:54 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static t_list	**gc_list(void)
{
	static t_list	*ptr_list[GC_CONTEXT_COUNT];

	return (ptr_list);
}

// ToDo: remove gc_free_all() is alrady in error_exit();
void	*gc_malloc(size_t size, t_gc_context context)
{
	void	*ptr;
	t_list	*new;
	t_list	**ptr_list;

	ptr = malloc(size);
	new = ft_lstnew(ptr);
	if (ptr == NULL || new == NULL)
	{
		free(ptr);
		free(new);
		gc_free_all();
		error_exit("malloc", "gc_malloc has failed", 1);
	}
	ptr_list = gc_list();
	ft_lstadd_front(&ptr_list[context], new);
	return (ptr);
}

void	gc_free_one(void *ptr, t_gc_context context)
{
	t_list	**ptr_list;
	t_list	*lst;
	t_list	*lst_before;

	ptr_list = gc_list();
	lst = ptr_list[context];
	lst_before = NULL;
	while (lst != NULL)
	{
		if (lst->content == ptr)
		{
			if (lst_before == NULL)
				ptr_list[context] = lst->next;
			else
				lst_before->next = lst->next;
			ft_lstdelone(lst, free);
			break ;
		}
		lst_before = lst;
		lst = lst->next;
	}
}

void	gc_free_context(t_gc_context context)
{
	t_list	**ptr_list;

	ptr_list = gc_list();
	ft_lstclear(&ptr_list[context], free);
	ptr_list[context] = NULL;
}

void	gc_free_all(void)
{
	t_list			**ptr_list;
	t_gc_context	context;

	ptr_list = gc_list();
	context = 0;
	while (context < GC_CONTEXT_COUNT)
	{
		ft_lstclear(&ptr_list[context], free);
		ptr_list[context] = NULL;
		context++;
	}
}
