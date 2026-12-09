/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   grid_helpers.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mydubov <mydubov@student.42warsaw.pl>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 03:23:10 by mydubov           #+#    #+#             */
/*   Updated: 2026/12/09 03:23:16 by mydubov          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bsq.h"

void	free_partial_grid(t_map_data *map, int allocated_rows)
{
	allocated_rows--;
	while (allocated_rows >= 0)
	{
		free(map->grid[allocated_rows]);
		allocated_rows--;
	}
}

int	allocate_grid(t_map_data *map)
{
	int	i;

	i = 0;
	if ((size_t)map->row_count > ((size_t)-1) / sizeof(char *))
		return (0);
	map->grid = malloc(sizeof(char *) * map->row_count);
	if (map->grid == NULL)
		return (0);
	while (i < map->row_count)
	{
		map->grid[i] = malloc(sizeof(char) * (map->row_length + 1));
		if (map->grid[i] == NULL)
		{
			free_partial_grid(map, i);
			free(map->grid);
			map->grid = NULL;
			return (0);
		}
		i++;
	}
	return (1);
}

void	populate_grid(char *str, t_map_data *map)
{
	int		row;
	size_t	column;
	size_t	i;

	row = 0;
	column = 0;
	i = map->start_index;
	while (row < map->row_count)
	{
		while (column < map->row_length)
		{
			map->grid[row][column] = str[i];
			i++;
			column++;
		}
		map->grid[row][column] = '\0';
		i++;
		row++;
		column = 0;
	}
}

void	free_grid(t_map_data *map)
{
	if (map->grid == NULL)
		return ;
	free_partial_grid(map, map->row_count);
	free(map->grid);
	map->grid = NULL;
}

void	print_grid(t_map_data *map)
{
	int	row;

	row = 0;
	while (row < map->row_count)
	{
		write(1, map->grid[row], map->row_length);
		write(1, "\n", 1);
		row++;
	}
}
