export module Ray;
import Vector;
import std;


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
