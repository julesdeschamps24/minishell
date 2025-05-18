#ifndef EXPAND_H
#define EXPAND_H

#include "minishell.h"

void	additional_tds_data(t_tds *tds);
int	ambigous_redir_check(char *str, t_data *data, t_tds *tds);
int redirection_dispatch(char *str, t_data *data, t_tds *tds);
int	var_ambigous_checker(char *str, t_data *data, t_tds *tds);
int	add_quotes(char ***str, int i, char quote_type, t_state state);
char *expand_heredoc(char *str, t_data *data);

#endif
