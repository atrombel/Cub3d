
#include "cgasser.h"
#include "atrombel.h"

static int	is_ray_on_wall(t_raycasting *ray, t_map *map)
{
	if (map->map_save[ray->map_y][ray->map_x] == '1')
		return (1);
	return (0);
}
//Digital Differential Analyzer algo
double	ray_dda(t_raycasting *ray, t_map *map)
{
	while (1)
	{
		if (ray->distance_v < ray->distance_h)
		{
			ray->map_x += ray->step_x;
			if (is_ray_on_wall(ray, map))
				return (ray->distance_v);
			ray->distance_v += ray->delta_v;
		}
		else
		{
			ray->map_y += ray->step_y;
			if (is_ray_on_wall(ray, map))
				return (ray->distance_h);
			ray->distance_h += ray->delta_h;
		}
	}
}
