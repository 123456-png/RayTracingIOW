export module Sphere;
import Vector;
import Core;
import std;



export class Sphere : public hittable
{
public:
	Sphere(const Vector3& center, double radius, std::shared_ptr<material> mat) : center{center}, radius{std::fmax(0,radius)}, mat(mat) {};


	// C центр сферы, P точка (проивзольная) = x,y,z; 
	// (C-P)(C-P) = (Cx - x)^2 + (Cy - y)^2 + (Cz - z)^2
	// Длина^2-скал произведение должна быть == радиусу^2. Тогда это точка сферы
	// Так как луч это Q + td; тогда 
	//	(-td + (C-Q)) * (-td + (C-Q)) = r^2
	// dt^2 * d -2td *(C-Q) + (C-Q)*(C-Q) = r^2; 
	// a = d*d;  b= -2d(C-Q);  c = (C-Q)(C-Q)-r^2;
	bool hit(const ray& r, interval ray_t, hitRecord& rec) const override
	{

		Vector3 OriginToCenter = center - r.origin();
		auto a = r.direction().LengthSquared();
		auto b = dot(r.direction(), OriginToCenter); //Сокращена 2^2
		auto c = OriginToCenter.LengthSquared() - radius * radius;
		auto D = b * b - a * c;

		if (D < 0)
		{
			return false;
		}
		
		auto sqrtD = std::sqrt(D);


		//Ближайщая точка в приемлимом диапазоне.

		auto root = (b - sqrtD) / a; //без 2a так как сократили.
		if (!ray_t.Surrounds(root)) {
			root = (b + sqrtD) / a;
			if (!ray_t.Surrounds(root))
				return false;
		}

		rec.t = root;
		rec.p = r.at(rec.t);
		Vector3 outwardNormal = (rec.p - center) / radius;
		rec.SetFaceNormal(r, outwardNormal);
		rec.mat = mat;
		return true;
	}











private :
	Vector3 center;
	double radius;
	std::shared_ptr<material> mat;
};