
#include "cgasser.h"
#include "atrombel.h"

// just to visually see the rays
void	draw_ray(t_data *data, double dist_wall)
{
	int	start_x;
	int	start_y;
	int	end_x;
	int	end_y;

	start_x = (int)(data->player.x * data->display.scale);
	start_y = (int)(data->player.y * data->display.scale);

	end_x = start_x
		+ (int)(cos(data->ray.angle_abs) * dist_wall * data->display.scale);
	end_y = start_y
		+ (int)(sin(data->ray.angle_abs) * dist_wall * data->display.scale);
	ft_draw_line(&data->display.frame,
		start_x, start_y, end_x, end_y, YELLOW);
	return ;
}

int raycasting_main(t_data* data)
{

	data->ray.angle_rel = -1 * (FOV / 2);
	data->render.nbr_ray = RAY_COUNT;
	while (data->render.nbr_ray > 0)
	{
		raycasting_init(data);
		data->render.dist_wall = ray_dda(&data->ray, &data->map);
		// draw_ray(data, data->render.dist_wall);// a delete maybe
		data->ray.angle_rel += ANGLE_INCREMENT;
		data->render.column_x = RAY_COUNT - data->render.nbr_ray;
		rendering_3d(data);
		data->render.nbr_ray--;
	}

	return (0);
}
