#include "minishell.h"


void manage_and()


if(tds->category == IS_AND)
manage_and(tds);
else if(tds->category == IS_OR)
manage_or(tds);
else if(tds->category == IS_PIPE)
manage_pipe(tds);
else if(tds->category == IS_REDIR)
manage_redir(tds);