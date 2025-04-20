#include "minishell.h"

void unset_cmd(t_data *data)
{
    if(data->is_env == FALSE)
        return;
    else
        data->is_env = FALSE;
}
