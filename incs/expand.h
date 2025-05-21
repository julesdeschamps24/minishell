#ifndef EXPAND_H
#define EXPAND_H

#include "minishell.h"

void	additional_tds_data(t_tds *tds);
int	ambigous_redir_check(char *str, t_data *data, t_tds *tds);
int redirection_dispatch(char *str, t_data *data, t_tds *tds);
int	var_ambigous_checker(char *str, t_data *data, t_tds *tds);
int	add_quotes(char ***str, int i, char quote_type, t_state state);
void	add_exit_code(char *str, int i, int code);
char	*expand_heredoc(char *str, t_data *data, bool *valid, int *n);
int exit_code_size(int code);

void	add_is_ambigous(t_tds *it, t_tds *head);
void	fill_all_ambious(t_tds *head);

#endif
