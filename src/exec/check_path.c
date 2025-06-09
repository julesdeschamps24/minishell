/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_path.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adrouin <adrouin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:42:32 by adrouin           #+#    #+#             */
/*   Updated: 2025/05/30 18:56:46 by adrouin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "minishell.h"
#include <stdlib.h>

char	*find_valid_path(char *cmd, char **part_path)
{
	char	*path;
	int		i;

	i = 0;
	while (part_path[i])
	{
		path = ft_strjoin(part_path[i], cmd);
		if (access(path, X_OK) == 0)
			return (path);
		free(path);
		i++;
	}
	return (NULL);
}

char	*check_path_env(char *cmd, t_data *data, int *no_path)
{
	char	**part_path;
	char	*path;

	part_path = ft_split(data->path + 5, ':');
	cmd = ft_strjoin("/", cmd);
	if (!part_path || !cmd)
	{
		(*no_path) = -1;
		return (NULL);
	}
	path = find_valid_path(cmd, part_path);
	if (path)
	{
		free_s_array(part_path);
		(*no_path) = 0;
		free(cmd);
		return (path);
	}
	free_s_array(part_path);
	(*no_path) = 1;
	free(cmd);
	return (NULL);
}

char	*check_path(char *cmd, t_data *data)
{
	char	*path;
	int		no_path;
	char	pwd[PATH_MAX];
	char	*tmp;

	no_path = 0;
	if (ft_strchr(cmd, (int) '/') != NULL)
		return (ft_strdup(cmd));
	if (data->path != NULL && data->is_env == true)
	{
		path = check_path_env(cmd, data, &no_path);
		if (no_path == -1 || (!path && no_path == 1))
			return (NULL);
		if (no_path == 0)
			return (path);
	}
	if (!getcwd(pwd, PATH_MAX))
		return (NULL);
	tmp = ft_strjoin("/", cmd);
	if (!tmp)
		return (NULL);
	path = ft_strjoin(pwd, tmp);
	free(tmp);
	if (!path)
		return (NULL);
	return (path);
}

int	do_access(char *path, char *cmd)
{
	if (!path)
	{
		printf("%s: command not found\n", cmd);
		close(STDIN_FILENO);
		return (127);
	}
	if (access(path, X_OK) == 0)
		return (1);
	return (0);
}
