/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tds_exec.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: judescha <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/18 03:45:18 by judescha          #+#    #+#             */
/*   Updated: 2025/06/18 03:45:18 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "minishell.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

static const char *cat_names[] = {
    "IS_CMD",
    "IS_PIPE",
    "IS_OR",
    "IS_AND",
    "IS_INFILE",
    "IS_OUTFILE",
    "IS_HEREDOC",
    "IS_PARENTHESIS",
    "IS_APPEND"
};

// Fonction d'affichage de la structure t_tds
void print_tds(const t_tds *tds) {
    if (!tds) {
        printf("t_tds is NULL\n");
        return;
    }
    printf("cmd: %s\n", tds->cmd ? tds->cmd : "(null)");

    printf("args:\n");
    if (tds->arg) {
        for (int i = 0; tds->arg[i]; i++) {
            printf("  arg[%d]: %s\n", i, tds->arg[i]);
        }
    } else {
        printf("  (null)\n");
    }

    printf("fd_r: %d\n", tds->fd_r);
    printf("is_ambigous: %s\n", tds->is_ambigous ? "true" : "false");
    printf("empty_cmd: %s\n", tds->empty_cmd ? "true" : "false");
    printf("is_exit: %s\n", tds->is_exit ? "true" : "false");
    printf("is_here_doc: %s\n", tds->is_here_doc ? "true" : "false");
    printf("heredoc_expand: %s\n", tds->heredoc_expand ? "true" : "false");
    printf("is_append: %s\n", tds->is_append ? "true" : "false");
    printf("is_near_pipe: %s\n", tds->is_near_pipe ? "true" : "false");
    printf("is_in_outfile: %s\n", tds->is_in_outfile ? "true" : "false");
    printf("is_in_infile: %s\n", tds->is_in_infile ? "true" : "false");
    printf("first_pipe: %s\n", tds->first_pipe ? "true" : "false");
    printf("code_exit: %d\n", tds->code_exit);
    printf("pid_child: %d\n", (int)tds->pid_child);
    printf("infile: %s\n", tds->infile ? tds->infile : "(null)");
    printf("outfile: %s\n", tds->outfile ? tds->outfile : "(null)");
    printf("pid: %d\n", (int)tds->pid);
    printf("fd_w: %d\n", tds->fd_w);
    printf("fd_to_close: %d\n", tds->fd_to_close);
    printf("last_fd: %d\n", tds->last_fd);
    printf("cat: %s\n", 
           (tds->cat >= 0 && tds->cat < sizeof(cat_names)/sizeof(*cat_names)) 
           ? cat_names[tds->cat] : "UNKNOWN");
}


void	manage_parenthesis(t_tds *tds, t_data *data)
{
	char	*tmp;

	tmp = ft_strdup(tds->cmd);
	if (!tmp)
		return ;
	subshell(tmp, data, tds);
	free(tmp);
}

bool	is_redirection(t_cat cat)
{
	if (cat == IS_HEREDOC || cat == IS_INFILE || cat == IS_OUTFILE
		|| cat == IS_APPEND)
		return (true);
	return (false);
}

int	tds_exec(t_tds *tds, t_data *data)
{
	const t_manager_func	managers[9] = {manage_cmd, manage_pipe, manage_or,
			manage_and, manage_infile, manage_outfile, manage_here_doc,
			manage_parenthesis, manage_append};

	tds = set_redirection(tds, data, tds);
	if (g_status_signal != 0)
	{
		tds->code_exit = 130;
		return (1);
	}
	if ((tds->left_root == NULL && is_redirection(tds->cat) == true)
		|| tds->code_exit != 0)
		return (0);
	if (is_redirection(tds->cat) == true)
		tds = tds->left_root;
	if (tds->cat == IS_OR || tds->cat == IS_AND || tds->cat == IS_PIPE)
		data->is_op = true;
	managers[tds->cat](tds, data);
	if (tds->first_pipe == true && (tds->cat == IS_CMD || tds->cat == IS_PIPE))
	{
		// print_tds(tds);
		// printf("\n\n\n\n\n'");
		// print_tds(tds->left_root);
		// printf("\n\n\n\n\n'");
		// print_tds(tds->right_root);
		wait_child(tds);
	}
	if (tds->cat == IS_PIPE)
		tds->code_exit = tds->right_root->code_exit;
	return (0);
}
