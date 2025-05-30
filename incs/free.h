/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:37:51 by adrouin           #+#    #+#             */
/*   Updated: 2025/05/30 16:37:51 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FREE_H
# define FREE_H

# include "minishell.h"

void	free_data(t_data *data);
void	free_tds(t_tds *head);
void	exec_free(t_data *data);
void	free_token(t_token *tok);
int		error_msg(char *msg, void *ptr, int floor);
void	free_alone_tds(t_tds *tds);

#endif
