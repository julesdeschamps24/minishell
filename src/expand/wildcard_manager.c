/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wildcard_manager.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:45:43 by adrouin           #+#    #+#             */
/*   Updated: 2025/05/30 16:45:44 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "error.h"
#include "libft.h"
#include "minishell.h"
#include "tokenization.h"
#include "wildcards.h"

int	update_tds(t_wildcards *token, t_tds *tds, char *str)
{
	if (tds->cat == IS_INFILE || tds->cat == IS_OUTFILE
		|| tds->cat == IS_APPEND)
		return (fill_redirection(token, tds));
	return (update_tds_arg(token, tds, str));
}

int	wildcard_monitor(char *str, t_tds *tds)
{
	t_wildcards	*token;
	int			index;

	token = init_wildcard_struct(str);
	if (!token)
		return (-1);
	index = update_tds(token, tds, str);
	free_wildcard(token);
	return (index);
}
