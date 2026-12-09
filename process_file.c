/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process_file.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mydubov <mydubov@student.42warsaw.pl>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 05:03:45 by mydubov           #+#    #+#             */
/*   Updated: 2026/12/09 05:03:45 by mydubov          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bsq.h"

int	file_operations_fully_complete(char *str, size_t len, t_map_data *map)
{
	if (!get_header(str, len, map) || !get_row_length(str, len, map))
	{
		free(str);
		return (0);
	}
	if (!validate_map(str, len, map) || !allocate_grid(map))
	{
		free(str);
		return (0);
	}
	return (1);
}

int	process_fd(int file)
{
	char		*str;
	size_t		len;
	t_map_data	map;

	map.grid = NULL;
	str = read_open_data(file, &len);
	if (str == NULL)
		return (0);
	if (!file_operations_fully_complete(str, len, &map))
		return (0);
	populate_grid(str, &map);
	free(str);
	if (!find_the_biggest_square(&map))
	{
		free_grid(&map);
		return (0);
	}
	print_grid(&map);
	free_grid(&map);
	return (1);
}

int	process_one_file(char *file_name)
{
	int	file;
	int	status;

	file = open(file_name, O_RDONLY);
	if (file == -1)
		return (0);
	status = process_fd(file);
	close(file);
	return (status);
}
