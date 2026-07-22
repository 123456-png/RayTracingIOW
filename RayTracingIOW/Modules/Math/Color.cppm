import Vector;
import Ray;
import std;

export module Color;
export
{
	using Color = Vector3; //Для простоты

	void write_color_PPM
	(std::ofstream& out, const Color& pixel_color)
	{
		auto r = pixel_color.x;
		auto g = pixel_color.y;
		auto b = pixel_color.z;



		int rbyte = static_cast<int>(std::clamp(255.999 * r, 0.0, 255.0));
		int gbyte = static_cast<int>(std::clamp(255.999 * g, 0.0, 255.0));
		int bbyte = static_cast<int>(std::clamp(255.999 * b, 0.0, 255.0));

		out << rbyte << " " << gbyte << " " << bbyte << "\n";
	}



	Color ray_color(const ray& r)
	{
		auto t = hit_sphere(Vector3(0, 0, -1), 0.5, r);
		if(t>0)
		{
			Vector3 N = normalized(r.at(t) - Vector3(0, 0, -1));
			return 0.5 * Color(N.x + 1, N.y + 1, N.z + 1);
		}
		Vector3 unit_direction = normalized(r.direction());
		auto a = 0.5 * (unit_direction.y + 1.0);
		return (1.0 - a) * Color(1.0, 1.0, 1.0) + a * Color(0.5, 0.7, 1.0);
	}


	


}