/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   garbage_collector.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yuawang <yuawang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 15:51:00 by mausperg          #+#    #+#             */
/*   Updated: 2025/07/23 14:19:46 by yuawang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../libft.h"

static t_list	**gc_list(void)
{
	static t_list	*ptr_list[GC_CONTEXT_COUNT];

	return (ptr_list);
}

// ToDo: correct exit colde.
void	*gc_malloc(size_t size, t_gc_context context)
{
	void	*ptr;
	t_list	*new;
	t_list	**ptr_list;

	ptr = malloc(size);
	new = gc_lstnew(ptr);
	if (ptr == NULL || new == NULL)
	{
		free(ptr);
		free(new);
		gc_free_all();
		ft_putstr_fd("gc_malloc has failed: ", STDERR_FILENO);
		ft_putstr_fd(strerror(errno), STDERR_FILENO);
		ft_putstr_fd("\n", STDERR_FILENO);
		exit(1);
	}
	ptr_list = gc_list();
	ft_lstadd_front(&ptr_list[context], new);
	return (ptr);
}

// ToDo: dont loop thru all context if the ptr is alrady found
void	gc_free(void *ptr)
{
	t_list			**ptr_list;
	t_list			*lst;
	t_list			*lst_before;
	t_gc_context	context;

	ptr_list = gc_list();
	context = -1;
	while (++context < GC_CONTEXT_COUNT)
	{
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
				break;
			}
			lst_before = lst;
			lst = lst->next;
		}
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
