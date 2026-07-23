
import std;

import Vector;
import Camera;
import Hittable;
import Hittable.Sphere;
import Math; 

std::ofstream OpenFile()
{
    std::filesystem::path Picture_path = std::filesystem::current_path();
    Picture_path /= "Output";
    std::filesystem::create_directories(Picture_path);
    Picture_path /= "Pic.ppm";


    std::ofstream Picture{ Picture_path };
    if (!Picture) { std::cout << "Pic dont open"; }
    return Picture;
}

int main()
{
    std::ofstream Picture = OpenFile();


    hittableList world;

    world.add(std::make_shared<Sphere>(Vector3(0, 0, -1), 0.5));
    world.add(std::make_shared<Sphere>(Vector3(0, -100.5, -1), 100));

    Camera cam;
    cam.aspect_ratio = 16.0 / 9.0;
    cam.pic_width = 400;
    cam.samplesPerPixel = 100;
    cam.Render(world, Picture);
}
