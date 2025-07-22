/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstmap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/18 10:43:37 by mausperg          #+#    #+#             */
/*   Updated: 2025/07/22 11:03:57 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

t_list	*ft_lstmap(t_list *lst, void *(*f)(void *), void (*del)(void *),
			t_gc_context context)
{
	t_list	*lst_return;
	t_list	*tmp;
	void	*f_return;

	lst_return = NULL;
	while (lst != NULL)
	{
		f_return = f(lst->content);
		tmp = ft_lstnew(f_return, context);
		if (tmp == NULL)
		{
			ft_lstclear(&lst_return, del);
			return (NULL);
		}
		ft_lstadd_back(&lst_return, tmp);
		lst = lst->next;
	}
	return (lst_return);
}
