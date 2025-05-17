#include "error.h"
#include "libft.h"
#include "minishell.h"
#include "tokenization.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int	manage_parenthesis(t_tds *tds, t_token *token)
{
	tds->cmd = ft_strdup(token->content);
	if (!tds->cmd)
		return (1);
	tds->cat = IS_PARENTHESIS;
	return (0);
}
