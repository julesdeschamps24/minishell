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

static	void	update_right_code(t_tds *tds, int nb)
{
	if (tds == NULL)
		return ;
	tds->code_exit = nb;
	if (tds->left_root != NULL)
		update_right_code(tds->left_root, nb);
	if (tds->right_root != NULL)
		update_right_code(tds->right_root, nb);
}

void	manage_or(t_tds *tds, t_data *data)
{
	t_tds	*temp;

	tds_exec(tds->left_root, data);
	tds->code_exit = tds->left_root->code_exit;
	if (tds->code_exit == -1)
		return ;
	if (tds->code_exit != 0)
	{
		temp = tds;
		update_right_code(temp->right_root, tds->code_exit);
		tds_exec(tds->right_root, data);
		tds->code_exit = tds->right_root->code_exit;
	}
}
