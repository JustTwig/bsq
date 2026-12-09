/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algorithm.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mboniato <mboniato@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 17:45:53 by mboniato          #+#    #+#             */
/*   Updated: 2026/12/08 19:13:41 by mboniato         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
typedef struct s_vec2
{
	int x;
	int y;
} t_vec2;

int		is_point_in_square(t_vec2 minPos, t_vec2 maxPos, t_vec2 point)
{
	if (point.x >= minPos.x && point.x <= maxPos.x &&
		point.y >= minPos.y && point.y <= maxPos.y)
		return 1;
	return 0;
}

int		does_collide(t_vec2 minPos, t_vec2 maxPos, int sizeX, int sizeY, t_vec2 *obstacles, int numObstacles)
{
	int		index;
	t_vec2	obstacle;

	if (minPos.x < 0 || minPos.x >= sizeX || minPos.y < 0 || minPos.y >= sizeY)
		return 1;
	if (maxPos.x < 0 || maxPos.x >= sizeX || maxPos.y < 0 || maxPos.y >= sizeY)
		return 1;
	index = 0;
	while (index < numObstacles)
	{
		obstacle = obstacles[index];
		if (is_point_in_square(minPos, maxPos, obstacle))
			return 1;
		index++;
	}
	return 0;
}

void	expand_points(t_vec2 *minPoint, t_vec2 *maxPoint, t_vec2 *directions, int dir)
{
	if (dir <= 1)
	{
		maxPoint->x += directions[dir].x;
		maxPoint->y += directions[dir].y;
	}
	else
	{
		minPoint->x += directions[dir].x;
		minPoint->y += directions[dir].y;
	}
}
int		count_obstacles(char **input, int sizeX, int sizeY, char c_obstacle)
{
	int	indexX;
	int	indexY;
	int	numObstacles;

	indexY = 0;
	numObstacles = 0;
	while (indexY < sizeY)
	{
		indexX = 0;
		while (indexX < sizeX)
		{
			if (input[indexY][indexX] == c_obstacle)
				numObstacles++;
			indexX += 1;
		}
		indexY += 1;
	}
	return (numObstacles);
}
void	parse_obstacles(char **input, int sizeX, int sizeY, char c_obstacle, t_vec2 *obstacles)
{
	int	obstacleIndex;
	int	indexX;
	int	indexY;

	obstacleIndex = 0;
	indexY = 0;
	while (indexY < sizeY)
	{
		indexX = 0;
		while (indexX < sizeX)
		{
			if (input[indexY][indexX] == c_obstacle)
			{
				printf("%d %d\n", indexX, indexY);
				obstacles[obstacleIndex] = (t_vec2){indexX, indexY};
				obstacleIndex += 1;
			}
			indexX += 1;
		}
		indexY += 1;
	}
}
void	write_output(char **str, int sizeX, int sizeY, t_vec2 minPos, t_vec2 maxPos, char c_out)
{
	int		indexX;
	int		indexY;
	char	c;

	indexY = 0;
	while (indexY < sizeY)
	{
		indexX = 0;
		while (indexX < sizeX)
		{
			c = str[indexY][indexX];
			if (is_point_in_square(minPos, maxPos, (t_vec2){indexX, indexY}))	
				c = c_out;
			write(1, &c, 1);
			indexX += 1;
		}
		write(1, "\n", 1);
		indexY += 1;
	}
}

void	calculate(char **input, int sizeX, int sizeY, char *chars)
{
	t_vec2	directions[4];
	int		numObstacles;
	t_vec2	*obstacles;
	int		currentObstacle;
	int		currentDirection;
	int		tempDirection;
	t_vec2	minPoint;
	t_vec2	maxPoint;
	t_vec2	bestSquare[2];
	t_vec2	previous[2];
	int		expandMode;
	int		isBigger;

	expandMode = 1;
	currentObstacle = 0;
	currentDirection = 0;
	directions[0] = (t_vec2){0, 1};
	directions[1] = (t_vec2){1, 0};
	directions[2] = (t_vec2){0, -1};
	directions[3] = (t_vec2){-1, 0};
	bestSquare[0] = (t_vec2){0, 0};
	bestSquare[1] = (t_vec2){0, 0};
	numObstacles = count_obstacles(input, sizeX, sizeY, chars[1]);
	obstacles = malloc(numObstacles * sizeof(t_vec2));
	if (obstacles == NULL)
		return;
	parse_obstacles(input, sizeX, sizeY, chars[1], obstacles);
	minPoint = (t_vec2){obstacles[currentObstacle].x + directions[currentDirection].x, obstacles[currentObstacle].y + directions[currentDirection].y};
	maxPoint = minPoint;
	while (currentObstacle < numObstacles)
	{
		if (currentDirection >= 4)
		{
			currentDirection = 0;
			currentObstacle += 1;
			if (currentObstacle > numObstacles)
				break ;
			minPoint = (t_vec2){obstacles[currentObstacle].x + directions[currentDirection].x, obstacles[currentObstacle].y + directions[currentDirection].y};
			maxPoint = minPoint;
		}
		if (currentObstacle > numObstacles)
			return;
		if (expandMode)
		{
			tempDirection = (currentDirection + 1) % 4;
			if (tempDirection < 0)
				tempDirection = 3;
			previous[0] = minPoint;
			previous[1] = maxPoint;
			expand_points(&minPoint, &maxPoint, &*directions, tempDirection);
			if (does_collide(minPoint, maxPoint, sizeX, sizeY, obstacles, numObstacles))
			{
				minPoint = previous[0];
				maxPoint = previous[1];
				tempDirection = (currentDirection - 1) % 4;
				if (tempDirection < 0)
					tempDirection = 3;
				expand_points(&minPoint, &maxPoint, &*directions, tempDirection);
				if (does_collide(minPoint, maxPoint, sizeX, sizeY, obstacles, numObstacles))
				{
					minPoint = previous[0];
					maxPoint = previous[1];
				}
			}
			expandMode = 0;
		}
		else
		{
			expand_points(&minPoint, &maxPoint, &*directions, currentDirection);
			expandMode = 1;
		}
		if (does_collide(minPoint, maxPoint, sizeX, sizeY, obstacles, numObstacles))
		{
			currentDirection += 1;
			if (currentDirection >= 4)
			{
				currentDirection = 0;
				currentObstacle += 1;
			}
			if (currentObstacle > numObstacles)
				break ;

			minPoint = (t_vec2){obstacles[currentObstacle].x + directions[currentDirection].x, obstacles[currentObstacle].y + directions[currentDirection].y};
			maxPoint = minPoint;
		}
		if (maxPoint.x - minPoint.x == maxPoint.y - minPoint.y)
		{
			isBigger = maxPoint.x - minPoint.x > bestSquare[0].x - bestSquare[1].x;
			if (isBigger ||
				(maxPoint.x - minPoint.x == bestSquare[0].x - bestSquare[1].x && maxPoint.y > bestSquare[0].y) ||
				(maxPoint.x - minPoint.x == bestSquare[0].x - bestSquare[1].x && maxPoint.y == bestSquare[0].y && minPoint.x < bestSquare[1].x))
			{
				bestSquare[0] = maxPoint;
				bestSquare[1] = minPoint;
			}
		}	
	}
	maxPoint = bestSquare[0];
	minPoint = bestSquare[1];
	printf("%d %d / %d %d\n", minPoint.x, minPoint.y, maxPoint.x, maxPoint.y);
	write_output(input, sizeX, sizeY, minPoint, maxPoint, chars[2]);
	free(obstacles);
}

int main(void)
{
	char chars[] = {'.', 'o', 'x'};
	char *input[] = {
		"..........",
		"..o.......",
		"......oo..",
		"......o...",
		"..........",
		"....o.....",
		"o.........",
		"..........",
		"...o......",
		"...o......"
	};

	calculate(input, 10, 10, chars);
}
