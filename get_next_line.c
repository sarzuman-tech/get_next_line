/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sarzuman <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/05 17:41:36 by sarzuman          #+#    #+#             */
/*   Updated: 2026/03/05 17:46:47 by sarzuman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*ft_strdup(const char *s)
{
	const char		*src;
	char			*arr;
	size_t			i;

	if (!s)
		return (NULL);
	i = 0;
	src = s;
	while (*src != '\0')
	{
		src++;
		i++;
	}
	src = s;
	arr = malloc(sizeof(char) * (i + 1));
	if (!arr)
		return (NULL);
	while (*src)
	{
		*arr = *src;
		arr++;
		src++;
	}
	*arr = '\0';
	return (arr - i);
}

size_t	ft_strlen(const char *c)
{
	int	i;

	i = 0;
	while (c[i] != '\0')
	{
		i++;
	}
	return (i);
}

char	*get_next_line(int fd)
{
	static char	*reminder;
	char		*buffer;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	if (!reminder)
		reminder = ft_strdup("");
	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (NULL);
	reminder = bufer_to_reminder(fd, buffer, reminder);
	free(buffer);
	if (!reminder)
		return (NULL);
	line = get_line_out(reminder);
	if (!line || line[0] == '\0')
	{
		free(reminder);
		reminder = NULL;
		free(line);
		return (NULL);
	}
	reminder = shlifovka(reminder);
	return (line);
}
// int main()
// {
// 	int a = open("test.txt", O_RDONLY);

// 	printf("%s", get_next_line(a));
// 	printf("%s", get_next_line(a));
// 	printf("%s", get_next_line(a));
// 	printf("%s", get_next_line(a));
// 	printf("%s", get_next_line(a));
// 	printf("%s", get_next_line(a));
// 	printf("%s", get_next_line(a));
// 	printf("%s", get_next_line(a));
// }
