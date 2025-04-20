#include "minishell.h"

//unset le PATH et donc env
void unset_cmd(t_data *data)
{
    if(data->is_env == FALSE)
        return;
    else
        data->is_env = FALSE;
}
