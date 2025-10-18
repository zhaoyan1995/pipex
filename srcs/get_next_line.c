/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ZHAOYAN <ZHAOYan@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/08 17:19:03 by ZHAOYAN           #+#    #+#             */
/*   Updated: 2025/07/26 06:10:12 by yanzhao          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*trim_after_bkl(char *line)
{
	size_t	i;
	size_t	j;
	char	*res;

	i = 0;
	while (line[i] && line[i] != '\n')
		i++;
	if (line[i] == '\n')
		i++;
	res = malloc(ft_strlen(line) - i + 1);
	if (!res)
		return (NULL);
	j = 0;
	while (line[i + j])
	{
		res[j] = line[i + j];
		j++;
	}
	res[j] = '\0';
	return (res);
}

char	*get_before_bkl(char *line)
{
	char	*result;
	size_t	len_result;
	size_t	i;

	i = 0;
	while (line[i] && line[i] != '\n')
		i++;
	if (line[i] == '\n')
		i++;
	result = malloc(i + 1);
	if (!result)
		return (NULL);
	len_result = i;
	i = 0;
	while (i < len_result)
	{
		result[i] = line[i];
		i++;
	}
	result[i] = '\0';
	return (result);
}

char	*read_fd(int fd, char *line)
{
	char	*buffer;
	char	*tmp;
	ssize_t	byte_read;

	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (free(line), NULL);
	byte_read = 1;
	while (byte_read > 0)
	{
		byte_read = read(fd, buffer, BUFFER_SIZE);
		if (byte_read == -1)
			return (free(buffer), free(line), NULL);
		buffer[byte_read] = '\0';
		tmp = ft_strjoin(line, buffer);
		if (!tmp)
			return (free(buffer), free(line), NULL);
		free(line);
		if (check_breakline(tmp) == 1)
			break ;
		line = tmp;
	}
	free(buffer);
	return (tmp);
}

void	ft_free_res(char **res)
{
	free(*res);
	*res = NULL;
}

char	*get_next_line(int fd, int last_call)
{
	static char	*res = NULL;
	char		*line;
	char		*tmp;

	if (fd < 0 || BUFFER_SIZE <= 0 || last_call == 1)
		return (ft_free_res(&res), NULL);
	if (res)
		line = ft_strjoin(res, "");
	else
		line = ft_strjoin("", "");
	if (!line)
		return (ft_free_res(&res), NULL);
	tmp = read_fd(fd, line);
	if (!tmp)
		return (ft_free_res(&res), NULL);
	if (ft_strlen(tmp) == 0)
		return (ft_free_res(&res), free(tmp), NULL);
	free(res);
	res = trim_after_bkl(tmp);
	if (!res)
		return (ft_free_res(&res), free(tmp), NULL);
	line = get_before_bkl(tmp);
	if (!line)
		return (ft_free_res(&res), free(tmp), NULL);
	return (free(tmp), line);
}
