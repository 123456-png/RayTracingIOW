export module Core:Material;
import Ray;
import Color;
import :Hittable;


export class material
{
public:
	virtual ~material() = default;

	virtual bool scatter(const ray& r_in, const hitRecord& rec, Color& attenuation, ray& scattered) const
	{
		return false;
	}
};

export class lambertian : public material
{
public:
	lambertian(const Color& albedo) : albedo(albedo) {}

	bool scatter(const ray& r_in, const hitRecord& rec, Color& attenuation, ray& scattered) const override
	{
		auto scatterDir = rec.normal + randomUnitVector();
		if (scatterDir.nearZero())
			scatterDir = rec.normal;
		scattered = ray(rec.p, scatterDir);
		attenuation = albedo;
		return true;

	}
private:
	Color albedo;
};

export class metal : public material {
public:
	metal(const Color& albedo, double fuzz) : albedo(albedo), fuzz(fuzz < 1 ? fuzz :1) {}

	bool scatter(const ray& r_in, const hitRecord& rec, Color& attenuation, ray& scattered) const override
	{
		Vector3 reflected = reflect(r_in.direction(), rec.normal);
		reflected = normalized(reflected) + (fuzz * randomUnitVector());
		scattered = ray(rec.p, reflected);
		attenuation = albedo;
		return true;
	}

private:
	Color albedo;
	double fuzz;
};