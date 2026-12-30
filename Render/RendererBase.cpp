#include "RendererBase.h"

RendererBase::RendererBase(int width, int height, int threads)
	: m_state(State::InitState)
	, m_resultImage(width, height, Palette::White)
	, m_abort{ false }
	, m_width(0)
	, m_height(0)
	, m_maxWidth(width)
	, m_maxHeight(height)
	, m_numThreads(threads)
	, m_vfov(90.0)
	, m_defocusAngle(0.0)
	, m_focusDist(10.0)
	, m_lookFrom(Vec3::Zero())
	, m_lookAt(Vec3(0.0, 0.0, -1.0))
	, m_vUp(Vec3(0.0, 1.0, 0.0))
	, m_samplePerPixel(10)
{
}

RendererBase::~RendererBase()
{
	for (auto& task : m_taskList)
	{
		if (task.isValid())
		{
			task.wait();
		}
	}
}

void RendererBase::Render()
{
	switch (m_state)
	{
	case State::InitState:
	{
		InitScene();
		m_state = State::Init;
	}
	break;

	case State::Init:
	{
		m_taskList.resize(m_numThreads);
		m_indexList.resize(m_numThreads);

		// spp系の初期化
		m_sqrtSpp = static_cast<int>(Sqrt(m_samplePerPixel));
		m_pixelSampleScale = 1.0 / (m_sqrtSpp * m_sqrtSpp);
		m_recipSqrtSpp = 1.0 / m_sqrtSpp;

		// カメラの用意
		double theta = ToRadians(m_vfov);
		double h = tan(theta / 2.0);
		auto viewportHeight = 2.0 * h * m_focusDist;
		auto viewportWidth = viewportHeight * (static_cast<double>(m_maxWidth) / m_maxHeight);
		m_cameraCenter = m_lookFrom;

		m_w = (m_lookFrom - m_lookAt).normalized();
		m_u = (Cross(m_vUp, m_w)).normalized();
		m_v = Cross(m_w, m_u);

		auto vu = viewportWidth * m_u;
		auto vv = viewportHeight * -m_v;

		m_du = vu / m_maxWidth;
		m_dv = vv / m_maxHeight;

		auto viewUpperLeft = m_cameraCenter - (m_focusDist * m_w) - vu / 2.0 - vv / 2.0;
		m_pixelLoc = viewUpperLeft + 0.5 * (m_du + m_dv);

		// defocus周りの処理
		auto defocusRadius = m_focusDist * Tan(ToRadians(m_defocusAngle / 2.0));
		m_defocusDiskU = m_u * defocusRadius;
		m_defocusDiskV = m_v * defocusRadius;

		m_state = State::InitThread;
	}
	break;

	case State::InitThread:
	{
		m_width = 0;
		m_height = 0;

		for (int i = 0; i < m_taskList.size(); i++)
		{
			// indexを更新してタスクをスタート
			m_indexList[i] = { m_width, m_height };
			m_taskList[i] = Async(&RendererBase::Shoot, this, m_width, m_height);

			// 超えることはないはず
			m_width++;
		}

		// 1pixel余計に動いてるので、1だけ下げておく
		m_width--;

		m_state = State::Processing;
	}
	break;

	case State::Processing:
	{
		bool isFinishCond = false;
		int count = 0;
		for (int i = 0; i < m_taskList.size(); i++)
		{
			// taskが終了している場合
			if (m_taskList[i].isReady())
			{
				std::lock_guard lock{ m_mutex };

				// 条件を更新
				isFinishCond = m_width >= m_maxWidth && m_height >= (m_maxHeight - 1);

				std::pair<int, int> index = m_indexList[i];

				// 対象のindex位置のカラーを更新
				Vec3 rayColor = m_taskList[i].get();

				// Nanを潰す
				rayColor.x = IsNaN(rayColor.x) ? 0.0 : rayColor.x;
				rayColor.y = IsNaN(rayColor.y) ? 0.0 : rayColor.y;
				rayColor.z = IsNaN(rayColor.z) ? 0.0 : rayColor.z;

				rayColor = Sqrt(rayColor); // linear to gamma
				Color color
				{
					static_cast<uint8>(Clamp(rayColor.x, 0.0, 0.999) * 256.0),
					static_cast<uint8>(Clamp(rayColor.y, 0.0, 0.999) * 256.0),
					static_cast<uint8>(Clamp(rayColor.z, 0.0, 0.999) * 256.0),
					255
				};

				m_resultImage[index.second][index.first] = color;

				// widthの位置がもう超えている
				if (m_width >= m_maxWidth)
				{
					// heightももう超えている
					if (m_height >= m_maxHeight - 1)
					{
						// 終了とみなしてよい
						count++;
						continue;
					}

					// widthが範囲外なのでheightを更新して、widthは初期位置へ
					m_height++; m_height = Clamp(m_height, 0, m_maxHeight - 1);
					m_width = 0;
				}
				else
				{
					// まだwidth側に動かせる
					m_width++;
				}

				// indexを更新してタスクをスタート
				m_indexList[i] = { m_width, m_height };
				m_taskList[i] = Async(&RendererBase::Shoot, this, m_width, m_height);
			}
			else
			{
				// 待機時は加算
				count++;
			}
		}

		// 終了条件:全てのスレッドが待機 + widthとheightが最大となっている
		if (isFinishCond && count >= m_numThreads)
		{
			m_state = State::Finish;
		}
	}
	break;
	case State::Finish:
		break;
	default:
		break;
	}
}

void RendererBase::Get(DynamicTexture& tex)
{
	std::lock_guard lock{ m_mutex };
	tex.fill(m_resultImage);
}

RayT RendererBase::MakeBaseRay(int u, int v, int sppu, int sppv)
{
	auto offset = SampleSquareStratified(sppu, sppv); // Square上にサンプルする
	auto pixelSample = m_pixelLoc + (u + offset.x) * m_du + (v + offset.y) * m_dv;

	auto rayOrigin = (m_defocusAngle <= 0.0) ? m_cameraCenter : DiskSample();
	auto rayDirection = pixelSample - rayOrigin;
	Ray r{ rayOrigin, rayDirection };
	double rayTime = Random();

	return RayT{ r, rayTime };
}

Vec3 RendererBase::DiskSample() const
{
	auto p = RandomVec2();
	return m_cameraCenter + (p.x * m_defocusDiskU) + (p.y * m_defocusDiskV);
}

Vec3 RendererBase::SampleSquareStratified(int sppu, int sppv)
{
	// jittered sampling
	auto px = ((sppu + Random()) * m_recipSqrtSpp) - 0.5;
	auto py = ((sppv + Random()) * m_recipSqrtSpp) - 0.5;
	return Vec3{ px, py, 0.0 };
}

Vec3 RendererBase::Shoot(const int width, const int height)
{
	Vec3 result = Vec3::Zero();
	int sppu = 0, sppv = 0;
	for (int i = 0; i < m_samplePerPixel; i++)
	{
		RayT r = MakeBaseRay(width, height, sppu, sppv);
		result += ShootNext(r, 0);

		// sppを次へ
		sppv++;
		if (sppv >= m_sqrtSpp)
		{
			sppv = 0;
			sppu++;
		}
	}

	return result / m_samplePerPixel;

}

