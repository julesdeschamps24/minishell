/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parenthesis.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: judescha <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/18 03:16:34 by judescha          #+#    #+#             */
/*   Updated: 2025/06/18 03:16:34 by judescha         ###   ########.fr       */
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
