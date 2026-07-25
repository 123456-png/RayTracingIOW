
export module Color;
import Vector;
import Ray;
import Math;
import std;


double linearToGamma(double linearColor)
{	
	if (linearColor > 0)
		return std::sqrt(linearColor);
	return 0;
}
export
{
	using Color = Vector3; //Для простоты

	void write_color_PPM
	(std::ofstream& out, const Color& pixel_color)
	{
		auto r = pixel_color.x;
		auto g = pixel_color.y;
		auto b = pixel_color.z;

		r = linearToGamma(r);
		g = linearToGamma(g);
		b = linearToGamma(b);
		static const interval intensity(0.000, 0.999);
		int rbyte = static_cast<int>(256 * intensity.Clamp(r));
		int gbyte = static_cast<int>(256 * intensity.Clamp(g));
		int bbyte = static_cast<int>(256 * intensity.Clamp(b));

		out << rbyte << " " << gbyte << " " << bbyte << "\n";
	}




	


}