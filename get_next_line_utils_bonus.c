/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sarzuman <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/05 17:41:52 by sarzuman          #+#    #+#             */
/*   Updated: 2026/03/05 17:47:14 by sarzuman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*ft_strchr(const char *s, int c)
{
	char	*out;

	out = (char *)s;
	while (*out != '\0')
	{
		if (*out == (char)c)
			return (out);
		out++;
	}
	if ((char)c == '\0')
		return (out);
	return (NULL);
}

char	*ft_strjoin(char const *s1, char const *s2)
{
	char			*arr;
	size_t			i;
	size_t			j;

	if (!s1 || !s2)
		return (NULL);
	arr = malloc(ft_strlen(s1) + ft_strlen(s2) + 1);
	if (!arr)
		return (NULL);
	i = 0;
	j = 0;
	while (s1[i])
	{
		arr[i] = s1[i];
		i++;
	}
	while (s2[j])
	{
		arr[i] = s2[j];
		i++;
		j++;
	}
	arr[i] = '\0';
	return (arr);
}

char	*bufer_to_reminder(int fd, char *buffer, char *reminder)
{
	char		*new_reminder;
	ssize_t		byte_read;

	if (!reminder)
		reminder = ft_strdup("");
	byte_read = 1;
	while (!(ft_strchr(reminder, '\n')) && byte_read != 0)
	{
		byte_read = read(fd, buffer, BUFFER_SIZE);
		if (byte_read == -1)
		{
			free(reminder);
			reminder = NULL;
			return (NULL);
		}
		buffer[byte_read] = '\0';
		new_reminder = ft_strjoin(reminder, buffer);
		free(reminder);
		reminder = new_reminder;
	}
	return (reminder);
}

char	*get_line_out(char *reminder)
{
	char	*new_line;
	int		count;
	int		j;

	if (!reminder)
		return (NULL);
	count = 0;
	while (reminder[count] != '\n' && reminder[count])
		count++;
	new_line = malloc(count + 2);
	if (!new_line)
		return (NULL);
	j = 0;
	while (j <= count && reminder[j])
	{
		new_line[j] = reminder[j];
		j++;
		if (reminder[j - 1] == '\n')
			break ;
	}
	new_line[j] = '\0';
	return (new_line);
}

char	*shlifovka(char *reminder)
{
	char	*new_reminder;
	int		search_n;
	int		j;

	search_n = 0;
	while (reminder[search_n] != '\n' && reminder[search_n])
		search_n++;
	if (reminder[search_n] == '\0')
	{
		free(reminder);
		return (NULL);
	}
	search_n++;
	j = 0;
	new_reminder = malloc(ft_strlen(reminder) - search_n);
	if (!new_reminder)
	{
		free(reminder);
		return (NULL);
	}
	while (reminder[search_n] != '\0')
		new_reminder[j++] = reminder[search_n++];
	new_reminder[j] = '\0';
	free(reminder);
	return (new_reminder);
}
