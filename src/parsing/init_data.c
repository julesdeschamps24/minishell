#include "minishell.h"

//Init un char** avec nom des built(util exec)
static bool init_built_in(t_data *data)
{
    data->built_in_name = ft_split("cd/echo/env/exit/export/unset", '/');
    if(data->built_in_name == NULL)
        return(FALSE);
    return(TRUE);
}
bool init_data(t_data *data)
{
    if(init_built_in(data) == FALSE)
        return(FALSE);
    return(TRUE);
}