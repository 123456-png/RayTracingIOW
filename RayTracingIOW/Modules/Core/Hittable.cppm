
export module Core:Hittable;
import Vector;
import Ray;
import std;
import Math;

//forward decl;
export class material;

export class hitRecord
{
public:
	Vector3 p;
	Vector3 normal;
	double t;
	std::shared_ptr<material> mat;
	bool frontFace; 

	void SetFaceNormal(const ray& r, const Vector3& outwardNormal)
	{
		frontFace = dot(r.direction(), outwardNormal) < 0;
		normal = frontFace ? outwardNormal : -outwardNormal;
	}

};



export class hittable
{
public:
	virtual ~hittable() = default;
	virtual bool hit(const ray& r, interval ray_t, hitRecord& rec) const = 0; //Чисто виртуальная
};

export class hittableList : public hittable
{
public:
	std::vector<std::shared_ptr<hittable>> objects;

	hittableList() {};
	hittableList(std::shared_ptr<hittable> obj) { add(obj); };

	// Больше сахара богу сахара
	void add(std::shared_ptr<hittable> obj)
	{
		objects.push_back(obj);
	}

	void clear() {
		objects.clear();
	}

	bool hit(const ray& r, interval ray_t, hitRecord& rec) const override
	{
		hitRecord tempRec;
		bool hitAny = false;
		auto closest = ray_t.max;

		for(const auto& obj : objects)
		{
			if(obj->hit(r, interval(ray_t.min, closest), tempRec))
			{
				hitAny = true;
				closest = tempRec.t;
				rec = tempRec;
			}
		}
		return hitAny;
	};
};
