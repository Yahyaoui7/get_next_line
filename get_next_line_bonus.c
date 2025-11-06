/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nyahyaou <nyahyaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 17:48:58 by nyahyaou          #+#    #+#             */
/*   Updated: 2025/11/05 11:10:29 by nyahyaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*get_next_line(int fd)
{
	static char	*rest[OPEN_MAX];
	char		*buffer;
	char		*line;
	int			bytes;

	if (fd < 0 || BUFFER_SIZE <= 0 || fd >= OPEN_MAX)
		return (NULL);
	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (NULL);
	bytes = 1;
	while (no_newline_in(rest[fd]) && bytes > 0)
	{
		bytes = read(fd, buffer, BUFFER_SIZE);
		if (bytes <= 0)
			break ;
		buffer[bytes] = '\0';
		rest[fd] = ft_strjoin(rest[fd], buffer);
	}
	free(buffer);
	if (!rest[fd] || !rest[fd][0])
		return (free(rest[fd]), rest[fd] = NULL, NULL);
	line = extract_until_newline(rest[fd]);
	rest[fd] = save_after_newline(rest[fd]);
	return (line);
}
