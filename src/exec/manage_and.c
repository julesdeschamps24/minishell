/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   manage_and.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:42:49 by adrouin           #+#    #+#             */
/*   Updated: 2025/05/30 16:42:50 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	manage_and(t_tds *tds, t_data *data)
{
	tds_exec(tds->left_root, data);
	tds->code_exit = tds->left_root->code_exit;
	if (tds->code_exit == 0)
	{
		tds_exec(tds->right_root, data);
		tds->code_exit = tds->right_root->code_exit;
	}
}
