/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:37:47 by adrouin           #+#    #+#             */
/*   Updated: 2025/05/30 16:37:48 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXPAND_H
# define EXPAND_H

# include "minishell.h"

void	additional_tds_data(t_tds *tds, t_data *data);
int		ambigous_redir_check(char *str, t_data *data, t_tds *tds);
int		redirection_dispatch(char *str, t_data *data, t_tds *tds);
int		var_ambigous_checker(char *str, t_data *data, t_tds *tds);
int		add_quotes(char ***str, int i, char quote_type, t_state state);
void	add_exit_code(char *str, int i, int code);
char	*expand_heredoc(char *str, t_data *data, bool *valid, int *n);
int		exit_code_size(int code);
void	add_is_ambigous(t_tds *it, t_tds *head);
void	fill_all_ambious(t_tds *head);

#endif
