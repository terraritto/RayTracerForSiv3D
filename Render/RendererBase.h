#pragma once
#include <Siv3D.hpp>
#include "../Util/RayT.h"
#include "../Hittable/HittableList.h"

// 基底
class RendererBase
{
public:
	RendererBase(int width, int height, int threads = 8);
	~RendererBase();

	virtual void Render();

	void Get(DynamicTexture& tex);

	[[nodiscard]]
	bool IsFinished() const { return m_state == State::Finish; }

protected:
	// spp
	void SetSamplePerPixel(int sample) { m_samplePerPixel = sample; }

	// 深度
	void SetMaxDepth(int depth) { m_maxDepth = depth; }

	// カメラ関係
	void SetVFov(double fov) { m_vfov = fov; }
	void SetLookFrom(Vec3 lookFrom) { m_lookFrom = lookFrom; }
	void SetLookAt(Vec3 lookAt) { m_lookAt = lookAt; }
	void SetVUp(Vec3 vUp) { m_vUp = vUp; }
	void SetDefocusAngle(double angle) { m_defocusAngle = angle; }
	void SetFocusDist(double dist) { m_focusDist = dist; }

protected:
	virtual Vec3 Shoot(const int width, const int height);
	virtual Vec3 ShootNext(const RayT& Ray, const int depth) = 0;

	RayT MakeBaseRay(int u, int v, int sppu, int sppv);
	Vec3 DiskSample() const;
	Vec3 SampleSquareStratified(int sppu, int sppv);

	// Sceneの生成
	virtual void InitScene() = 0;

protected:
	enum class State
	{
		InitState,
		Init,
		InitThread,
		Processing,
		Finish
	};


protected:
	Array<AsyncTask<Vec3>> m_taskList;
	Array<std::pair<int, int>> m_indexList;

	State m_state;

	Image m_resultImage;

	std::atomic<bool> m_abort;
	int m_width, m_height;
	int m_maxWidth, m_maxHeight;

	std::mutex m_mutex;

	int m_numThreads;

	// Camera関係
	Vec3 m_du, m_dv;
	Vec3 m_cameraCenter;
	Vec3 m_pixelLoc;
	Vec3 m_background;
	double m_vfov;
	double m_defocusAngle;
	double m_focusDist;

	Vec3 m_lookFrom;
	Vec3 m_lookAt;
	Vec3 m_vUp;

	Vec3 m_u, m_v, m_w;

	Vec3 m_defocusDiskU, m_defocusDiskV;

	int m_samplePerPixel;

	// Sampleのjitter化用
	double m_pixelSampleScale;
	int m_sqrtSpp;
	double m_recipSqrtSpp;

	// 深度
	int m_maxDepth = 50;
	const int LimitDepth = 64; // Stack Overflow対策

	// Object関係
	std::shared_ptr<HittableList> m_world;
	std::shared_ptr<HittableList> m_lights;
};
