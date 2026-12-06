#include"FanGeometry.h"
#include<cmath>

namespace
{
	constexpr float Pi = 3.14159265358979323846f;
}

GeometryData FanGeometry::Rod(float yStart, float yEnd,
	const std::function<float(float)>& radiusX,
	const std::function<float(float)>& radiusZ,
	const glm::vec3& color, int lengthSegments, int sides)
{
	GeometryData data;
	const int rings = lengthSegments + 1;

	for (int i = 0; i < rings; i++)
	{
		float t = static_cast<float>(i) / lengthSegments;
		float y = yStart + (yEnd - yStart) * t;
		float rx = glm::max(radiusX(t), 0.0001f);
		float rz = glm::max(radiusZ(t), 0.0001f);

		for (int s = 0; s < sides; s++)
		{
			float theta = 2.0f * Pi * s / sides;
			float ct = glm::cos(theta);
			float st = glm::sin(theta);

			Vertex vertex;
			vertex.position = glm::vec3(rx * ct, y, rz * st);
			vertex.normal = glm::normalize(glm::vec3(ct / rx, 0.0f, st / rz));
			vertex.texCoord = glm::vec2(static_cast<float>(s) / sides, t);
			vertex.color = color * (0.92f + 0.08f * t);
			data.vertices.push_back(vertex);
		}
	}

	for (int i = 0; i < lengthSegments; i++)
	{
		for (int s = 0; s < sides; s++)
		{
			int next = (s + 1) % sides;
			int a = i * sides + s;
			int b = i * sides + next;
			int c = (i + 1) * sides + s;
			int d = (i + 1) * sides + next;
			data.indices.push_back(a);
			data.indices.push_back(c);
			data.indices.push_back(b);
			data.indices.push_back(b);
			data.indices.push_back(c);
			data.indices.push_back(d);
		}
	}

	auto addCap = [&](float y, bool bottom)
	{
		Vertex center;
		center.position = glm::vec3(0.0f, y, 0.0f);
		center.normal = glm::vec3(0.0f, bottom ? -1.0f : 1.0f, 0.0f);
		center.texCoord = glm::vec2(0.5f, 0.5f);
		center.color = color;
		GLuint centerIndex = static_cast<GLuint>(data.vertices.size());
		data.vertices.push_back(center);

		float t = bottom ? 0.0f : 1.0f;
		float rx = glm::max(radiusX(t), 0.0001f);
		float rz = glm::max(radiusZ(t), 0.0001f);
		for (int s = 0; s < sides; s++)
		{
			float theta = 2.0f * Pi * s / sides;
			Vertex vertex = center;
			vertex.position = glm::vec3(rx * glm::cos(theta), y, rz * glm::sin(theta));
			data.vertices.push_back(vertex);
		}

		for (int s = 0; s < sides; s++)
		{
			int current = centerIndex + 1 + s;
			int next = centerIndex + 1 + (s + 1) % sides;
			if (bottom)
			{
				data.indices.push_back(centerIndex);
				data.indices.push_back(next);
				data.indices.push_back(current);
			}
			else
			{
				data.indices.push_back(centerIndex);
				data.indices.push_back(current);
				data.indices.push_back(next);
			}
		}
	};

	addCap(yStart, true);
	addCap(yEnd, false);
	return data;
}

GeometryData FanGeometry::CylinderZ(float radius, float halfLength, float centerZ,
	const glm::vec3& color, int sides)
{
	GeometryData data;
	for (int ring = 0; ring < 2; ring++)
	{
		float z = centerZ + (ring == 0 ? -halfLength : halfLength);
		for (int s = 0; s < sides; s++)
		{
			float theta = 2.0f * Pi * s / sides;
			Vertex vertex;
			vertex.position = glm::vec3(radius * glm::cos(theta), radius * glm::sin(theta), z);
			vertex.normal = glm::vec3(glm::cos(theta), glm::sin(theta), 0.0f);
			vertex.texCoord = glm::vec2(static_cast<float>(s) / sides, static_cast<float>(ring));
			vertex.color = color;
			data.vertices.push_back(vertex);
		}
	}

	for (int s = 0; s < sides; s++)
	{
		int next = (s + 1) % sides;
		int a = s;
		int b = next;
		int c = sides + s;
		int d = sides + next;
		data.indices.push_back(a);
		data.indices.push_back(b);
		data.indices.push_back(c);
		data.indices.push_back(b);
		data.indices.push_back(d);
		data.indices.push_back(c);
	}

	auto addCap = [&](float z, bool front)
	{
		Vertex center;
		center.position = glm::vec3(0.0f, 0.0f, z);
		center.normal = glm::vec3(0.0f, 0.0f, front ? 1.0f : -1.0f);
		center.texCoord = glm::vec2(0.5f, 0.5f);
		center.color = color;
		GLuint centerIndex = static_cast<GLuint>(data.vertices.size());
		data.vertices.push_back(center);

		for (int s = 0; s < sides; s++)
		{
			float theta = 2.0f * Pi * s / sides;
			Vertex vertex = center;
			vertex.position = glm::vec3(radius * glm::cos(theta), radius * glm::sin(theta), z);
			data.vertices.push_back(vertex);
		}

		for (int s = 0; s < sides; s++)
		{
			int current = centerIndex + 1 + s;
			int next = centerIndex + 1 + (s + 1) % sides;
			data.indices.push_back(centerIndex);
			if (front)
			{
				data.indices.push_back(current);
				data.indices.push_back(next);
			}
			else
			{
				data.indices.push_back(next);
				data.indices.push_back(current);
			}
		}
	};

	addCap(centerZ - halfLength, false);
	addCap(centerZ + halfLength, true);
	return data;
}

GeometryData FanGeometry::Combine(const std::vector<GeometryData>& parts)
{
	GeometryData result;
	for (const GeometryData& part : parts)
	{
		GLuint offset = static_cast<GLuint>(result.vertices.size());
		result.vertices.insert(result.vertices.end(), part.vertices.begin(), part.vertices.end());
		for (GLuint index : part.indices)
		{
			result.indices.push_back(index + offset);
		}
	}
	return result;
}

GeometryData FanGeometry::PanelGrid(int radialSegments, int widthSegments, const glm::vec3& color)
{
	GeometryData data;
	const int columns = widthSegments + 1;
	for (int i = 0; i <= radialSegments; i++)
	{
		float t = static_cast<float>(i) / radialSegments;
		for (int k = 0; k <= widthSegments; k++)
		{
			Vertex vertex;
			vertex.position = glm::vec3(0.0f);
			vertex.normal = glm::vec3(0.0f, 0.0f, 1.0f);
			vertex.texCoord = glm::vec2(static_cast<float>(k) / widthSegments, t);
			vertex.color = color;
			data.vertices.push_back(vertex);
		}
	}

	for (int i = 0; i < radialSegments; i++)
	{
		for (int k = 0; k < widthSegments; k++)
		{
			int a = i * columns + k;
			int b = a + 1;
			int c = (i + 1) * columns + k;
			int d = c + 1;
			data.indices.push_back(a);
			data.indices.push_back(c);
			data.indices.push_back(b);
			data.indices.push_back(b);
			data.indices.push_back(c);
			data.indices.push_back(d);
		}
	}
	return data;
}
