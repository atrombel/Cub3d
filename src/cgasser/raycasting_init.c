
#include "cgasser.h"
#include "atrombel.h"

void	print_ray(t_raycasting *ray) // a delete
{
	if (!ray)
		return ;
	printf("=== RAY DEBUG ===\n");
	printf("delta_h        : %f\n", ray->delta_h);
	printf("delta_v        : %f\n", ray->delta_v);
	printf("distance_h     : %f\n", ray->distance_h);
	printf("distance_v     : %f\n", ray->distance_v);
	printf("step_x         : %d\n", ray->step_x);
	printf("step_y         : %d\n", ray->step_y);
	printf("x              : %f\n", ray->x);
	printf("y              : %f\n", ray->y);
	printf("angle_abs : %f\n", ray->angle_abs);
	printf("angle_rel : %f\n", ray->angle_rel);
	printf("map_x          : %d\n", ray->map_x);
	printf("map_y          : %d\n", ray->map_y);
	printf("=================\n");
}

// dir_x is the horizontal component of the ray's direction vector.
// delta_x is the horizontal distance to the next vertical grid boundary.
void	ray_first_delta_v(t_raycasting *ray)
{
	double	dir_x;
	double	delta_x;

	dir_x = cos(ray->angle_abs);
	if (dir_x < EPSILON && dir_x > (EPSILON * -1))
	{
		ray->step_x = 0;
		ray->distance_v = INFINITY;
		ray->delta_v = INFINITY;
	}
	else if (dir_x < 0)
	{
		ray->step_x = -1;
		dir_x *= -1;
		delta_x = ray->x - ray->map_x;
		ray->distance_v = delta_x / dir_x;
		ray->delta_v = 1 / dir_x;
	}
	else if (dir_x > 0)
	{
		ray->step_x = 1;
		delta_x = (ray->map_x + 1) - ray->x;
		ray->distance_v = delta_x / dir_x;
		ray->delta_v = 1 / dir_x;
	}
}

void	ray_first_delta_h(t_raycasting *ray)
{
	double dir_y;
	double	delta_y;

	dir_y = sin(ray->angle_abs);
	if (dir_y < EPSILON && dir_y > (EPSILON * -1))
	{
		ray->step_y = 0;
		ray->distance_h = INFINITY;
		ray->delta_h = INFINITY;
	}
	else if (dir_y < 0)
	{
		ray->step_y = -1;
		dir_y *= -1;
		delta_y = ray->y - ray->map_y;
		ray->distance_h = delta_y / dir_y;
		ray->delta_h = 1 / dir_y;
	}
	else if (dir_y > 0)
	{
		ray->step_y = 1;
		delta_y = (ray->map_y + 1) - ray->y;
		ray->distance_h = delta_y / dir_y;
		ray->delta_h = 1 / dir_y;
	}
}

void	raycasting_init(t_data* data)
{
	data->ray.delta_h = 0;
	data->ray.delta_v = 0;
	data->ray.x = data->player.x;
	data->ray.y = data->player.y;
	data->ray.angle_abs = data->player.angle + data->ray.angle_rel;
	data->ray.map_x = (int)data->player.x;// a tester
	data->ray.map_y = (int)data->player.y;// a tester
	ray_first_delta_v(&data->ray);
	ray_first_delta_h(&data->ray);
	//print_ray(&data->ray);
}
