#include "error.h"
#include "minishell.h"
#include <stdlib.h>

//Init un char** avec nom des built(util exec)
static bool init_built_in(t_data *data)
{
    data->built_in_name = ft_split("cd/echo/env/exit/export/unset/env", '/');
    if(data->built_in_name == NULL)
	{
		err_msg(MEM_ALLOC_MSG, data, 1);
        return(false);
	}
    return(true);
}

bool init_data(t_data *data)
{
    data->is_op = false;
    if(init_built_in(data) == false)
        return(false);
    return(true);
}
