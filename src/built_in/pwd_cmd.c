#include "./minishell.h"

void pwd_cmd(t_tds *tds)
{
    char path[PATH_MAX];
    
    if(!getcwd(path, PATH_MAX))
    {
        tds->code_exit = -1;
        return;
    }
    ft_printf("%s\n", path);
    tds->code_exit = 0;
}
