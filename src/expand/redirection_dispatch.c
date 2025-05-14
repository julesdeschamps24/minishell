#include "error.h"
#include "expand.h"
#include "libft.h"
#include "minishell.h"
#include "tokenization.h"
#include "wildcards.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

int redirection_dispatch(char *str, t_data *data, t_tds *tds)
{
	if(tds->cat != IS_HEREDOC)
	{
		if(var_ambigous_checker(str, data, tds) == 1)
			return (-1);
	}
	if(tds->is_ambigous == false)
	{

	}
	//on expand la string 
	//check des wildcards
	//retire les quotes
	//on assigne tds->cmd a expand_str;
}
