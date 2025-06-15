/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parenthesis.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:40:18 by adrouin           #+#    #+#             */
/*   Updated: 2025/05/30 16:40:19 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "error.h"
#include "libft.h"
#include "minishell.h"
#include "tokenization.h"
#include <stdio.h>

int	init_parenthesis(t_tds *tds, t_token *token)
{
	tds->cmd = ft_strdup(token->content);
	if (!tds->cmd)
		return (1);
	tds->cat = IS_PARENTHESIS;
	return (0);
}
