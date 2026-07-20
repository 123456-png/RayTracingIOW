
import std;

import Vector;
import Color;
import Ray;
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


class Main
{
public:
    float aspect_ratio = 16 / 9.0;
    int pic_width = 256;
    int pic_height = 1;
    Vector3 camera_center;

    Vector3  pixel_delta_v;
    Vector3  pixel_delta_u;
    Vector3  pixel00_loc = Vector3();
    void CameraSetUp()
    {

        pic_height = static_cast<int> (pic_width / aspect_ratio);
        pic_height = (pic_height < 1) ? 1 : pic_height;

        auto focal_length = 1.0;
        auto viewport_height = 2.0;
        auto viewport_width = viewport_height * (static_cast<double>(pic_width) / pic_height);
        //camera_center = Vector3{0, 0, 0};

        auto viewport_u = Vector3{ viewport_width, 0, 0 };
        auto viewport_v = Vector3{ 0, -viewport_height , 0 };

        pixel_delta_u = viewport_u / pic_width;
        pixel_delta_v = viewport_v / pic_height;

        auto viewport_upper_left = camera_center - Vector3(0, 0, focal_length)
            - viewport_u / 2 - viewport_v / 2;
        pixel00_loc = viewport_upper_left + 0.5 * (pixel_delta_u + pixel_delta_v);
    }

};





int main()
{
    Main* Programm = new Main;
    Programm->CameraSetUp();
    std::ofstream Picture = OpenFile();

  

    Picture << "P3\n" << Programm->pic_width << " " << Programm->pic_height << "\n256\n";
    
    for (int i = 0; i< Programm->pic_height; i++)
    {
        //std::clog << "\rScanlines remaining: " << (pic_height - i) << ' ' << std::flush;
        for (int j = 0; j< Programm->pic_width; j++)
        {
            auto pixel_center = Programm->pixel00_loc + (i * Programm->pixel_delta_v) + (j * Programm->pixel_delta_u);
            auto ray_direction = pixel_center - Programm->camera_center;
            ray r(Programm->camera_center, ray_direction);

            auto pixel_color = ray_color(r);
           write_color_PPM(Picture, pixel_color);
        }
        //std::clog << "\rDone.                 \n";
    }
  
    std::cout << "Picture created";
}
