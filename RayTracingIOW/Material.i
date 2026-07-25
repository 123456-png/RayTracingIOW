#line 1 "E:\\RayTracingIOW\\RayTracingIOW\\Modules\\Core\\Material.cppm"
import Hittable;
import Ray;
import Color;

export __preprocessed_module Material;

export class material
{
public:
	virtual ~material() = default;

	virtual bool scatter(const ray& r_in, const hitRecord& rec, Color& attenuation, ray& scattered) const
	{
		return false;
	}


};
