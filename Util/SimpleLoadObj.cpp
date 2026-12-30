#include "SimpleLoadObj.h"

SimpleLoadObj::SimpleLoadObj(String fileName)
	: m_fileName(fileName)
{
	LoadFile();
}

void SimpleLoadObj::LoadFile()
{
	// objじゃないならダメ
	if (m_fileName.split('.').back() != U"obj")
	{
		return;
	}

	// ファイルをオープン
	TextReader reader{ m_fileName };

	// ファイルのオープン失敗
	if (not reader)
	{
		throw Error{ U"Failed to open." };
	}

	String line;
	while (reader.readLine(line))
	{
		if (line.empty()) { continue; }

		auto dataList = line.split(' ');
		// 頂点
		if (dataList[0] == U"v")
		{
			Vec3 vertex;
			vertex.x = Parse<double>(dataList[1]);
			vertex.y = Parse<double>(dataList[2]);
			vertex.z = Parse<double>(dataList[3]);

			m_vertices.push_back(vertex);
		}

		// インデックス
		if (dataList[0] == U"f")
		{
			Vec3 index;

			for (int i = 0; i < 3; i++)
			{
				if (dataList.includes(U"/"))
				{
					auto faceList = dataList[i + 1].split('/');
					index.getPointer()[i] = Parse<int>(faceList[0]);
				}
				else
				{
					index.getPointer()[i] = Parse<int>(dataList[i + 1]);
				}
			}

			m_indices.push_back(index);
		}
	}
}
