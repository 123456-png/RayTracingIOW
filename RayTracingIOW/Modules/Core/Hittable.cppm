import Vector;
import Ray;
export module Hittable;

export class hit_record
{
public:
	Vector3 p;
	Vector3 normal;
	double t;
};



export class hittable
{
public:
	virtual ~hittable() = default;
	virtual bool hit(const ray& r, double ray_tmin, double ray_tmax, hit_record& rec) const = 0; //Чисто виртуальная


};