/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_list.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <adrouin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/12 15:21:31 by adrouin           #+#    #+#             */
/*   Updated: 2025/03/14 14:06:59 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_list	*ft_lstlast(t_list *lst)
{
	if (!lst)
		return (lst);
	while (lst->next)
		lst = lst->next;
	return (lst);
}

void	ft_lstaddback(t_list **lst, t_list *new)
{
	t_list	*last;

	if (lst)
	{
		if (*lst)
		{
			last = ft_lstlast(*lst);
			last->next = new;
		}
		else
			*lst = new;
	}
}

t_list *ft_lstnew(const char *str)
{
    t_list *new = (t_list *)malloc(sizeof(t_list));
    if(!new)
        return(NULL);
    new->str = ft_strdup(str);
    if(!new->str)
        return(NULL);
    new->next = NULL;
    return(new);
}

void add_to_list(t_list **head, char **env)
{
    int i;
    t_list *new;

    i = 0;
    while(env[i])
    {
        new = ft_lstnew(env[i]);
        ft_lstaddback(head, new);
        i++;
    }
}

void init_env_list(t_data *data, char **env)
{
    int i;

    i = 0;
    data->env = NULL;
    add_to_list(&data->env, env);
}
