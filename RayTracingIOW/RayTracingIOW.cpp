
import std;

import Vector;
import Camera;
import Sphere;
import Color;
import Core;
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

    auto material_ground = std::make_shared<lambertian>(Color(0.8, 0.8, 0.0));
    auto material_center = std::make_shared<lambertian>(Color(0.1, 0.2, 0.5));
    auto material_left = std::make_shared<metal>(Color(0.8, 0.8, 0.8), 0.8);
    auto material_right = std::make_shared<metal>(Color(0.8, 0.6, 0.2), 0.8);

    world.add(std::make_shared<Sphere>(Vector3(0.0, -100.5, -1.0), 100.0, material_ground));
    world.add(std::make_shared<Sphere>(Vector3(0.0, 0.0, -1.2), 0.5, material_center));
    world.add(std::make_shared<Sphere>(Vector3(-1.0, 0.0, -1.0), 0.5, material_left));
    world.add(std::make_shared<Sphere>(Vector3(1.0, 0.0, -1.0), 0.5, material_right));

    Camera cam;
    cam.aspect_ratio = 16.0 / 9.0;
    cam.pic_width = 400;
    cam.samplesPerPixel = 100;
    cam.maxDepth = 50;
    cam.Render(world, Picture);
}
