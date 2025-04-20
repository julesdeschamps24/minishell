#include "./minishell.h"

//Ecrit le pwd actuel
void pwd_cmd(void)
{
    char path[PATH_MAX];
    
    if(!getcwd(path, PATH_MAX))
        return;
    ft_printf("%s\n", path);
}
