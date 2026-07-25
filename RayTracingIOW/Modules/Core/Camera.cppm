export module Camera;
import Color;
import Vector;
import Core;
import Ray;
import Math;
import std;


export class Camera
{
public:
	double aspect_ratio = 16 / 9.0;
	int pic_width = 400;
	int samplesPerPixel = 1;
	int maxDepth = 10;

	void Render(const hittable& world, std::ofstream& picture)
	{
		Init();

		picture << "P3\n" << pic_width << " " << pic_height << "\n256\n";

		for (int i = 0; i < pic_height; i++)
		{
			//std::clog << "\rScanlines remaining: " << (pic_height - i) << ' ' << std::flush;
			for (int j = 0; j < pic_width; j++)
			{
				auto pixel_center = pixel00_loc + (i *pixel_delta_v) + (j * pixel_delta_u);
				auto ray_direction = pixel_center -camera_center;
				ray r(camera_center, ray_direction);

				Color pixel_color(0,0,0);
				for(int sample=0; sample < samplesPerPixel; sample++)
				{
					ray r = getRay(i, j);
					pixel_color += ray_color(r, maxDepth, world);
				}

				write_color_PPM(picture, pixelSamplesScale * pixel_color);
			}
			//std::clog << "\rDone.                 \n";
		}

		std::cout << "Picture created";
	}


private:
	int pic_height = 1;
	Vector3 camera_center;
	double pixelSamplesScale;
	Vector3  pixel_delta_v;
	Vector3  pixel_delta_u;
	Vector3  pixel00_loc = Vector3();

	void Init()
	{

		pic_height = static_cast<int> (pic_width / aspect_ratio);
		pic_height = (pic_height < 1) ? 1 : pic_height;

		pixelSamplesScale = 1.0 / samplesPerPixel;

		auto focal_length = 1.0;
		auto viewport_height = 2.0;
		auto viewport_width = viewport_height * (static_cast<double>(pic_width) / pic_height);


		camera_center = Vector3{0, 0, 0};

		auto viewport_u = Vector3{ viewport_width, 0, 0 };
		auto viewport_v = Vector3{ 0, -viewport_height , 0 };

		pixel_delta_u = viewport_u / pic_width;
		pixel_delta_v = viewport_v / pic_height;

		auto viewport_upper_left = camera_center - Vector3(0, 0, focal_length)
			- viewport_u / 2 - viewport_v / 2;
		pixel00_loc = viewport_upper_left + 0.5 * (pixel_delta_u + pixel_delta_v);
	}


	Color ray_color(const ray& r, int depth,const hittable& world)
	{
		if (depth < 0) return Color(0, 0, 0);
		hitRecord rec;
		if (world.hit(r, interval(0.001, inf), rec))
		{
			ray scattered; 
			Color attenuation;
			if (rec.mat->scatter(r, rec, attenuation, scattered))
				return attenuation * ray_color(scattered, depth - 1, world);
			return Color(0, 0, 0);
		}

		Vector3 unit_direction = normalized(r.direction());
		auto a = 0.5 * (unit_direction.y + 1.0);
		return (1.0 - a) * Color(1.0, 1.0, 1.0) + a * Color(0.5, 0.7, 1.0);
	}


	ray getRay(int i, int j) const
	{
		auto offset = sampleSquare();
		auto pixelSample = pixel00_loc + ((j + offset.x) * pixel_delta_u) + ((i + offset.y) * pixel_delta_v);

		auto ray_origin = camera_center;
		auto ray_direction = pixelSample - ray_origin;
		return ray(ray_origin, ray_direction);
	}

	Vector3 sampleSquare() const //Вектор к случайной точке в квадрате [-.5,-.5]-[+.5,+.5] 
	{	
		return Vector3(randomDoubleNormalize() - 0.5, randomDoubleNormalize() - 0.5, 0);
	}




};