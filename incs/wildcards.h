/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wildcards.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:38:06 by adrouin           #+#    #+#             */
/*   Updated: 2025/05/30 16:38:10 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef WILDCARDS_H
# define WILDCARDS_H

# include "minishell.h"

typedef struct s_wildcards
{
	char	**files;
	char	*str;
	bool	is_start;
	bool	is_middle;
	bool	is_end;
	int		nb_token;
}			t_wildcards;

bool		wildcard_in(char *str);
int			wildcard_monitor(char *str, t_tds *tds);
int			update_tds_arg(t_wildcards *token, t_tds *tds, char *str);
int			fill_redirection(t_wildcards *token, t_tds *tds);
t_wildcards	*init_wildcard_struct(char *str);
int			token_counter(char *str);
int			str_size(char *str, int i);
char		*extract_token(char *str, int *j, t_wildcards *data_token, int k);
void		sort_wildcards(t_wildcards *token);
int			cut_token(t_wildcards *token, char *str, int nb_token);
void		free_wildcard(t_wildcards *token);
bool		pattern_matching(char *str, char *file, t_wildcards *token);
int			add_files(t_wildcards *token);
int			size_with_quotes(char *s);

#endif
