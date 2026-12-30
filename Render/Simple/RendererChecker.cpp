#include "RendererChecker.h"
#include "../../Hittable/ConstantMedium.h"
#include "../../Hittable/QuadObject.h"
#include "../../Hittable/SphereObject.h"
#include "../../Hittable/BVH/BVHNode.h"
#include "../../Hittable/BVH/SAHCostNode.h"
#include "../../Hittable/Translate.h"
#include "../../Hittable/RotateY.h"
#include "../../Hittable/ModelObject.h"
#include "../../Util/Utility.h"
#include "../../Material/Dielectric.h"
#include "../../Material/DiffuseLight.h"
#include "../../Material/GGX.h"
#include "../../Material/Lambertian.h"
#include "../../Material/Metal.h"
#include "../../Texture/CheckerTexture.h"
#include "../../Texture/NoiseTexture.h"
#include "../../Pdf/CosinePdf.h"
#include "../../Pdf/HittablePdf.h"
#include "../../Pdf/LightPdf.h"
#include "../../Pdf/MixturePdf.h"

Vec3 RendererChecker::Shoot(const RayT& r, const int depth)
{
	auto RayColor = [this](const RayT& r, const int depth)
		{
			HitRecord rec;
			auto infinite = std::numeric_limits<double>::infinity();
			if (!m_world->Hit(r, Interval(0.001, infinite), rec))
			{
				// 最初の場合のみ寄与を蓄積
				if (depth == 0)
				{
					return m_background;
				}
				return Vec3::Zero();
			}

			ScatterRecord sRec;
			Vec3 emission = rec.m_material->Emitted(r, rec, rec.m_uv, rec.m_p);

			double pdfVal = 0.0;

			// materialから反射方向とカラーを算出
			if (!rec.m_material->Scatter(r, rec, sRec))
			{
				if (depth == 0)
				{
					// 最初に光源に当たった場合は寄与を蓄積
					return emission;
				}

				return Vec3::Zero(); // 最初でない場合はそのまま返す 
			}

			// ロシアンルーレット
			float russian = sRec.m_attenuation.maxComponent();
			if (depth > LimitDepth)
			{
				// Stack Overflow対策で反射回数が一定以上なら確率を一気に下げていく
				russian *= pow(0.5, depth - LimitDepth);
			}

			if (depth >= m_maxDepth)
			{
				if (russian <= Random())
				{
					return emission;
				}
			}
			else
			{
				// depthが到達してない場合はロシアンルーレットは起動しない
				russian = 1.0f;
			}

			if (sRec.m_isSkipPdf)
			{
				return sRec.m_attenuation * Shoot(sRec.m_skipPdfRay, depth + 1);
			}

			auto lightPtr = std::make_shared<LightPdf>(m_lights, rec.m_p);
			auto mixturePdf = std::make_shared<MixturePdf>(lightPtr, sRec.m_pdf);

			// NEE
			Vec3 neeEvaluate = Vec3::Zero();
			Vec3 pathEvaluate = Vec3::Zero();
			float lightPdf;
			{
				// pdfからライト情報を取得
				LightInfo info = lightPtr->GenerateLightInfo();

				// Light方向に飛ばすrayを構築
				Vec3 lightDir = (info.m_position - rec.m_p).normalized();
				RayT lightRay{ Ray{rec.m_p, lightDir }, r.m_time };

				// Light方向にrayを飛ばす
				HitRecord lightRec;
				if (!m_world->Hit(lightRay, Interval(0.001, info.m_distance - 0.001f), lightRec))
				{
					// ライト手前までで当たらなければ、
					// 何にも遮蔽されてないので、寄与を蓄積する
					double cosine1 = Abs(Dot(rec.m_normal, lightDir));
					double cosine2 = Abs(Dot(info.m_normal, -lightDir));

					// PathTracing側のPDFを用意
					float pathPDF;

					Vec3 bsdf = rec.m_material->Evaluate(rec, r.m_ray.direction.xyz(), lightDir, &pathPDF, nullptr);
					double G = cosine1 * cosine2 / (info.m_distance * info.m_distance);

					// MISのPDFを計算
					lightPdf = info.m_pdf; // LightのPDF
					pathPDF *= G; // G項も考慮に入れる
					float misWeight = lightPdf / (lightPdf + pathPDF); // MISを計算

					neeEvaluate = misWeight * bsdf * G * info.m_le / info.m_pdf;
				}
			}

			// PathTrace
			{
				// 方向を取得
				ScatterRecord pRec;
				rec.m_material->Scatter(r, rec, pRec);
				RayT nextRay = RayT{ Ray{rec.m_p, pRec.m_pdf->Generate()} , r.m_time };

				HitRecord lightRec;
				if (m_world->Hit(nextRay, Interval(0.001, infinite), lightRec))
				{
					if (lightRec.m_material->IsLight())
					{
						// 衝突したのがLightの場合のみ寄与を蓄積
						// ライト手前までで当たらなければ、
						// 何にも遮蔽されてないので、寄与を蓄積する
						double cosine1 = Abs(Dot(rec.m_normal, nextRay.m_ray.direction.xyz()));
						double cosine2 = Abs(Dot(lightRec.m_normal, -nextRay.m_ray.direction.xyz()));
						double distance = lightRec.m_p.distanceFrom(rec.m_p);

						// 幾何項の逆数
						float invG = distance * distance / cosine2;

						// PathTracing側のPDFを用意
						float pathPDF = pRec.m_pdf->Value(nextRay.m_ray.direction.xyz());
						float lightPDF = 1.0f / (lightRec.info.m_pdf) * invG;
						float mis = pathPDF / (pathPDF + lightPDF);

						// Path側の寄与を追加
						pathEvaluate = mis * pRec.m_attenuation * cosine1 * lightRec.info.m_le / pathPDF;
					}
				}
			}

			RayT scattered;

			// Light分のPDFはもうすでに入れているため、今回はpdfに計上しない
			scattered = RayT{ Ray{rec.m_p, sRec.m_pdf->Generate() }, r.m_time };
			pdfVal = sRec.m_pdf->Value(scattered.m_ray.getDirection());

			double scatteringPdf = rec.m_material->ScatteringPdf(r, rec, scattered);
			// ロシアンルーレットの確率で除算
			Vec3 scatter = neeEvaluate; // neeを計上
			scatter += pathEvaluate; // pathを計上
			scatter += sRec.m_attenuation * scatteringPdf * Shoot(scattered, depth + 1) / pdfVal / russian;

			return emission + scatter;
		};

	return RayColor(r, depth);
}

void RendererChecker::InitScene()
{
	SetSamplePerPixel(100);
	SetMaxDepth(5);

	SetVFov(40.0);
	SetLookFrom(Vec3(278.0, 278.0, -800.0));
	SetLookAt(Vec3(278.0, 278.0, 0.0));
	SetVUp(Vec3(0.0, 1.0, 0.0));
	SetDefocusAngle(0.0);

	m_background = Vec3::Zero();

	// Objectの用意
	m_world = std::make_shared<HittableList>();
	m_lights = std::make_shared<HittableList>();

	auto red = std::make_shared<Lambertian>(Vec3{ 0.65, 0.05, 0.05 });
	auto white = std::make_shared<Lambertian>(Vec3::One() * 0.73);
	auto green = std::make_shared<Lambertian>(Vec3{ 0.12, 0.45, 0.15 });
	auto checker = std::make_shared<CheckerTexture>(100.0, Vec3{ 1,1,0 }, Vec3{ 0,1,1 });
	auto tex = std::make_shared<Lambertian>(checker);
	auto light = std::make_shared<DiffuseLight>(Vec3::One() * 15.0);

	m_world->Add(std::make_shared<QuadObject>(Vec3(555.0, 0.0, 0.0), Vec3(0.0, 0.0, 555.0), Vec3(0.0, 555.0, 0.0), green));
	m_world->Add(std::make_shared<QuadObject>(Vec3(0.0, 0.0, 555.0), Vec3(0.0, 0, -555.0), Vec3(0.0, 555.0, 0.0), red));
	m_world->Add(std::make_shared<QuadObject>(Vec3(0.0, 555.0, 0.0), Vec3(555.0, 0.0, 0.0), Vec3(0.0, 0.0, 555.0), white));
	m_world->Add(std::make_shared<QuadObject>(Vec3(0.0, 0.0, 555.0), Vec3(555.0, 0.0, 0.0), Vec3(0.0, 0.0, -555.0), tex));
	m_world->Add(std::make_shared<QuadObject>(Vec3(555.0, 0.0, 555.0), Vec3(-555.0, 0.0, 0.0), Vec3(0.0, 555.0, 0.0), white));
	m_world->Add(std::make_shared<QuadObject>(Vec3(213.0, 554.0, 227.0), Vec3(130.0, 0.0, 0.0), Vec3(0.0, 0.0, 105.0), light));

	// BVHの生成
	m_world = std::make_shared<HittableList>(std::make_shared<BVHNode>(*m_world));

	// lightの生成
	auto m = std::make_shared<Mat>();
	m_lights->Add(std::make_shared<QuadObject>(Vec3(213.0, 554.0, 227.0), Vec3(130.0, 0.0, 0.0), Vec3(0.0, 0.0, 105.0), light));
}
