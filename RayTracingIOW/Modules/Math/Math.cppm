export module Math;
import std;

export
{
	const double inf = std::numeric_limits<double>::infinity();
	const double pi = 3.1415926535897932385;

	inline double degreesToRadians(double degrees)
	{
		return degrees * pi / 180.0;
	}


	inline double randomDoubleNormalize() // [0,1)
	{
		static std::uniform_real_distribution<double> distribution(0.0, 1.0);
		static std::mt19937 generator;
		return distribution(generator);
	}
	inline double randomDouble(double min, double max) // remap [0,1) -> [min, max)
	{
		return min + (max - min) * randomDoubleNormalize();
	}

	
	class interval
	{
	public:
		double min, max;
		interval() : min{ +inf }, max{ -inf } {} //Пустой

		interval(double min, double max) : min{ min }, max{ max } {}

		double Size() const
		{
			return max - min;
		}
		bool Contains(double x) const
		{
			return min <= x && x <= max;
		}
		bool Surrounds(double x) const
		{
			return min < x && x < max;
		}
		double Clamp(double x) const
		{
			if (x < min) return min;
			if (x > max) return max;
			return x;
		}
		static const interval empty, universe;
	};

		const interval interval::empty = interval(+inf, -inf);
		const interval interval::universe = interval(-inf, +inf);
}



