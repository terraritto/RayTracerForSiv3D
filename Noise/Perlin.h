#pragma once
#include <Siv3D.hpp>

class Perlin
{
public:
	Perlin()
	{
		m_randVec.resize(PointCount);
		for (int i = 0; i < PointCount; i++)
		{
			m_randVec[i] = RandomVec3(1.0);
		}

		PerlinGeneratePerm(m_permX);
		PerlinGeneratePerm(m_permY);
		PerlinGeneratePerm(m_permZ);
	}

	double Noise(const Vec3& p) const
	{
		auto u = p.x - Floor(p.x);
		auto v = p.y - Floor(p.y);
		auto w = p.z - Floor(p.z);

		auto i = static_cast<int>(Floor(p.x));
		auto j = static_cast<int>(Floor(p.y));
		auto k = static_cast<int>(Floor(p.z));

		Vec3 c[2][2][2];

		for (int di = 0; di < 2; di++)
		{
			for (int dj = 0; dj < 2; dj++)
			{
				for (int dk = 0; dk < 2; dk++)
				{
					c[di][dj][dk] = m_randVec
						[
							m_permX[(i + di) & 255] ^
							m_permY[(j + dj) & 255] ^
							m_permZ[(k + dk) & 255]
						];
				}
			}
		}

		return PerlinInterp(c, u, v, w);
	}

	double Turb(const Vec3& p, int depth) const
	{
		auto accum = 0.0;
		auto tempP = p;
		auto weight = 1.0;

		for (int i = 0; i < depth; i++)
		{
			accum += weight * Noise(tempP);
			weight *= 0.5;
			tempP *= 2.0;
		}

		return Abs(accum);
	}

protected:
	void PerlinGeneratePerm(Array<int>& perm)
	{
		perm.resize(PointCount);

		for (int i = 0; i < PointCount; i++)
		{
			perm[i] = i;
		}

		Permute(perm, PointCount);
	}

	void Permute(Array<int>& perm, int n)
	{
		for (int i = n - 1; i > 0; i--)
		{
			int target = Random(0, i);
			int tmp = perm[i];
			perm[i] = perm[target];
			perm[target] = tmp;
		}
	}

	double TrilinearInterp(double c[2][2][2], double u, double v, double w) const
	{
		auto accm = 0.0;

		for (int i = 0; i < 2; i++)
		{
			for (int j = 0; j < 2; j++)
			{
				for (int k = 0; k < 2; k++)
				{
					accm +=
						(i * u + (1 - i) * (1 - u)) *
						(j * v + (1 - j) * (1 - v)) *
						(k * w + (1 - k) * (1 - w)) *
						c[i][j][k];
				}
			}
		}

		return accm;
	}

	double PerlinInterp(Vec3 c[2][2][2], double u, double v, double w) const
	{
		auto uu = u * u * (3.0 - 2.0 * u);
		auto vv = v * v * (3.0 - 2.0 * v);
		auto ww = w * w * (3.0 - 2.0 * w);

		auto accm = 0.0;

		for (int i = 0; i < 2; i++)
		{
			for (int j = 0; j < 2; j++)
			{
				for (int k = 0; k < 2; k++)
				{
					Vec3 weight{u - i, v - j, w - k};
					accm +=
						(i * uu + (1 - i) * (1 - uu)) *
						(j * vv + (1 - j) * (1 - vv)) *
						(k * ww + (1 - k) * (1 - ww)) *
						Dot(c[i][j][k], weight);
				}
			}
		}

		return accm;
	}

protected:
	const int PointCount = 256;
	Array<Vec3> m_randVec;
	Array<int> m_permX, m_permY, m_permZ;
};
