#include "minishell.h"

void exit_exec(t_data *data, char *reason, int level)
{
    if(level == 0)
    {
        printf(reason);
        
    }
}