static int	update_pwd_and_oldpwd(t_data *data, t_tds *tds, char path[PATH_MAX])
{
	struct stat info;

	if (getcwd(path, PATH_MAX) == NULL)
		return (1);
	data->old_pwd = ft_strdup(path);
	if (data->old_pwd == NULL)
		return (1);
	char *tt=ft_strdup(path);
	tt = ft_strjoin(path, "/");
	tt = ft_strjoin(tt, tds->arg[1]);
	if(stat(tt, &info) != 0)
		return(1);
	int sol = S_ISDIR(info.st_mode);
	if(S_ISDIR(info.st_mode) == 0)
	{
		printf("Not a directory\n");
		return(1);
	}
	if (chdir(tds->arg[1]) == -1)
		return (1);
	if (getcwd(path, PATH_MAX) == NULL)
		return (1);
	data->pwd = ft_strdup(path);
	if (data->pwd == NULL)
		return (1);
	return (0);
}

void	cd_cmd(t_data *data, t_tds *tds)
{
	char	path[PATH_MAX];

	if (update_pwd_and_oldpwd(data, tds, path) == 1)
	{
		tds->code_exit = 1;
		return ;
	}
	tds->code_exit = 0;
}
