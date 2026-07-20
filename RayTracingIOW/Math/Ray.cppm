import Vector;
import std;
export module Ray;

export class ray
{
public:
	ray() {}

	const Vector3& origin() const { return orig; }
	const Vector3& direction() const { return dir; }
	ray(const Vector3& origin, const Vector3& direction) : orig(origin), dir(direction) {}


	Vector3 at(double t) const
	{
		return orig + t * dir;
	}
private:
	Vector3 orig;
	Vector3 dir;

};
export
{
	// 5.
	// C центр сферы, P точка (проивзольная) = x,y,z; 
	// (C-P)(C-P) = (Cx - x)^2 + (Cy - y)^2 + (Cz - z)^2
	// Длина^2-скал произведение должна быть == радиусу^2. Тогда это точка сферы
	// Так как луч это Q + td; тогда 
	//	(-td + (C-Q)) * (-td + (C-Q)) = r^2
	// dt^2 * d -2td *(C-Q) + (C-Q)*(C-Q) = r^2; 
	// a = d*d;  b= -2d(C-Q);  c = (C-Q)(C-Q)-r^2;
	double  hit_sphere(const Vector3& center, double radius, const ray& r)
	{
		
		Vector3 OriginToCenter = center - r.origin();
		auto a = r.direction().LengthSquared();
		auto b =  dot(r.direction(), OriginToCenter); //Сокращена 2^2
		auto c = OriginToCenter.LengthSquared() - radius * radius;
		auto D = b * b -  a * c; 
		
		if(D < 0)
		{
			return -1.0;
		}
		else
		{	//Корень, точка столкновения.
			return (b - std::sqrt(D)) / (a);
		}
	}










}