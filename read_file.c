/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_file.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mydubov <mydubov@student.42warsaw.pl>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 05:25:27 by mydubov           #+#    #+#             */
/*   Updated: 2026/12/08 05:25:27 by mydubov          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bsq.h"

int	grow_buffer(char **str, size_t len, size_t *cap)
{
	size_t	i;
	char	*copy;

	i = 0;
	if (*cap > (((size_t)-1) / 2))
		return (0);
	copy = malloc(*cap * 2);
	if (copy == NULL)
		return (0);
	*cap *= 2;
	while (i < len)
	{
		copy[i] = (*str)[i];
		i++;
	}
	free(*str);
	*str = copy;
	return (1);
}

void	append_from_buffer(char *str, char *buffer, size_t *len, ssize_t n)
{
	size_t	i;

	i = 0;
	while (i < (size_t)n)
	{
		str[*len] = buffer[i];
		(*len)++;
		i++;
	}
}

int	read_chunks(int file, char **str, size_t *len, size_t *cap)
{
	ssize_t	n;
	char	buffer[4096];

	n = read(file, buffer, sizeof(buffer));
	if (n <= 0)
	{
		return (-1);
	}
	while (n > 0)
	{
		if ((size_t)n > *cap - *len - 1)
		{
			if (!grow_buffer(str, *len, cap))
			{
				return (-1);
			}
		}
		append_from_buffer(*str, buffer, len, n);
		n = read(file, buffer, sizeof(buffer));
	}
	if (n < 0)
		return (-1);
	return (0);
}

char	*read_open_data(int file, size_t *out_len)
{
	size_t	len;
	size_t	cap;
	char	*str;

	*out_len = 0;
	cap = 16384;
	if (file == -1)
		return (NULL);
	str = malloc(cap);
	len = 0;
	if (str == NULL)
		return (NULL);
	if (read_chunks(file, &str, &len, &cap) == -1)
	{
		free(str);
		return (NULL);
	}
	str[len] = '\0';
	*out_len = len;
	return (str);
}
