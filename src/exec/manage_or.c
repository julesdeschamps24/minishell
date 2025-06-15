/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   manage_or.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:43:06 by adrouin           #+#    #+#             */
/*   Updated: 2025/05/30 17:19:01 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <stdio.h>

void	manage_or(t_tds *tds, t_data *data)
{
	tds_exec(tds->left_root, data);
	tds->code_exit = tds->left_root->code_exit;
	if (tds->code_exit == -1)
		return ;
	if (tds->code_exit != 0)
	{
		tds_exec(tds->right_root, data);
		tds->code_exit = tds->right_root->code_exit;
	}
}
