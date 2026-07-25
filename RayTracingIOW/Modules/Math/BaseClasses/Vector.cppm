

export module Vector;
import Math;
import std;
export class Vector3
{
public:
	double x, y, z;

	Vector3() : x(0), y(0), z(0) {}
	Vector3(double c1, double c2, double c3) : x(c1), y(c2), z(c3) {}


	double LengthSquared() const {
		return x * x + y * y + z * z;
	};
	double Length() const
	{
		return std::sqrt(LengthSquared());
	};

	static Vector3 Random()
	{
		return Vector3(randomDoubleNormalize(), randomDoubleNormalize(), randomDoubleNormalize());
	}
	static Vector3 Random(double min, double max)
	{
		return Vector3(randomDouble(min, max), randomDouble(min, max), randomDouble(min, max));
	}

	bool nearZero() const
	{
		auto s = 1e-8;
		return (std::fabs(x) < s) && (std::fabs(y) < s) && (std::fabs(z) < s);
	}
	
	Vector3& Normalize()
	{
		auto Len = Length();
		x /= Len;
		y /= Len;
		z /= Len;
		return *this;
	}

	Vector3 operator-() const {
		return Vector3(-x, -y, -z);
	}

	double operator[](int i) const { return (&x)[i]; }
	double& operator[](int i) {
		return (&x)[i];
	}

	Vector3& operator +=(const Vector3& v) {
		x += v.x;
		y += v.y;
		z += v.z;
		return *this;
	}

	Vector3& operator *=(double k)
	{
		x *= k;
		y *= k;
		z *= k;
		return *this;
	}

	Vector3& operator /=(double k)
	{
		x /= k;
		y /= k;
		z /= k;
		return *this;
	}

};

export
{
	inline std::ostream& operator<<(std::ostream& out, const Vector3& v) {
		return out << v.x << ' ' << v.y << ' ' << v.z;
	}

	inline Vector3 operator+(const Vector3& u, const Vector3& v) {
		return Vector3(u.x + v.x, u.y + v.y, u.z + v.z);
	}

	inline Vector3 operator-(const Vector3& u, const Vector3& v) {
		return Vector3(u.x - v.x, u.y - v.y, u.z - v.z);
	}

	inline Vector3 operator*(const Vector3& u, const Vector3& v) {
		return Vector3(u.x * v.x, u.y * v.y, u.z * v.z);
	}

	inline Vector3 operator*(double t, const Vector3& v) {
		return Vector3(t * v.x, t * v.y, t * v.z);
	}

	inline Vector3 operator*(const Vector3& v, double t) {
		return t * v;
	}

	inline Vector3 operator/(const Vector3& v, double t) {
		return (1 / t) * v;
	}

	inline double dot(const Vector3& u, const Vector3& v) {
		return u.x * v.x
			+ u.y * v.y
			+ u.z * v.z;
	}

	inline Vector3 cross(const Vector3& u, const Vector3& v) {
		return Vector3(u.y * v.z - u.z * v.y,
			u.z * v.x - u.x * v.z,
			u.x * v.y - u.y * v.x);
	}

	inline Vector3 normalized(const Vector3& v) {
		return v / v.Length();
	}

	inline Vector3 randomUnitVector()
	{
		while(true)
		{
			auto p = Vector3::Random(-1, 1);
			auto lensq = p.LengthSquared();
			if (1e-160 < lensq && lensq <= 1)
				return p /std::sqrt(lensq);
		}
	}

	inline Vector3 randomOnHemisphere(const Vector3& normal)
	{
		Vector3 onUnitSphere = randomUnitVector();
		if (dot(onUnitSphere, normal) > 0.0)
			return onUnitSphere;
		else
			return -onUnitSphere;
	}
	inline Vector3 reflect(const Vector3& v, const Vector3& n)
	{
		return v - 2 * dot(v, n) * n;
	}
}