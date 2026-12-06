#include"Fan.h"
#include"FanShader.h"
#include"FanGeometry.h"
#include<cmath>
#include<glm/gtc/matrix_transform.hpp>

namespace
{
	constexpr float Pi = 3.14159265358979323846f;
	const glm::vec3 WoodColor(0.46f, 0.25f, 0.12f);
	const glm::vec3 HandleColor(0.34f, 0.17f, 0.08f);
	const glm::vec3 BrassColor(0.86f, 0.66f, 0.26f);
	const glm::vec3 PaperColor(0.98f, 0.95f, 0.88f);

	Mesh BuildRib()
	{
		GeometryData data = FanGeometry::Rod(0.0f, 2.58f,
			[](float t) { return glm::mix(0.048f, 0.026f, t) + 0.004f * glm::sin(Pi * t); },
			[](float t) { return glm::mix(0.021f, 0.012f, t); },
			WoodColor, 12, 8);
		return Mesh(data.vertices, data.indices);
	}

	Mesh BuildHandle()
	{
		GeometryData data = FanGeometry::Rod(-0.02f, -1.05f,
			[](float t) { return 0.068f * (0.86f + 0.14f * glm::sin(Pi * t)) * (1.0f - 0.22f * t * t); },
			[](float t) { return 0.044f * (0.88f + 0.12f * glm::sin(Pi * t)) * (1.0f - 0.18f * t * t); },
			HandleColor, 16, 12);
		return Mesh(data.vertices, data.indices);
	}

	Mesh BuildPivot()
	{
		GeometryData pin = FanGeometry::CylinderZ(0.052f, 0.145f, 0.0f, BrassColor, 24);
		GeometryData frontWasher = FanGeometry::CylinderZ(0.092f, 0.011f, 0.152f, BrassColor * 0.82f, 24);
		GeometryData backWasher = FanGeometry::CylinderZ(0.092f, 0.011f, -0.152f, BrassColor * 0.82f, 24);
		GeometryData data = FanGeometry::Combine({ pin, frontWasher, backWasher });
		return Mesh(data.vertices, data.indices);
	}
}

Fan::Fan()
	: ribMesh(BuildRib()),
	  handleMesh(BuildHandle()),
	  pivotMesh(BuildPivot()),
	  lastOpeningAngle(-1.0f)
{
	GeometryData grid = FanGeometry::PanelGrid(RadialSegments, WidthSegments, PaperColor);
	panelIndices = grid.indices;
	const int panelCount = RibCount - 1;

	for (int panel = 0; panel < panelCount; panel++)
	{
		std::vector<Vertex> vertices = grid.vertices;
		float tint = (panel % 2 == 0) ? 1.0f : 0.94f;
		for (Vertex& vertex : vertices)
		{
			vertex.color *= tint;
		}
		panelVertices.push_back(vertices);
		panelMeshes.push_back(Mesh(vertices, panelIndices, GL_DYNAMIC_DRAW));
	}
}

float Fan::RibAngle(int index, float openingAngle)
{
	return -openingAngle * 0.5f + openingAngle * static_cast<float>(index) / static_cast<float>(RibCount - 1);
}

void Fan::RecalculateNormals(std::vector<Vertex>& vertices)
{
	const int columns = WidthSegments + 1;
	const int rows = RadialSegments + 1;

	for (int i = 0; i < rows; i++)
	{
		int previousRow = glm::max(i - 1, 0);
		int nextRow = glm::min(i + 1, RadialSegments);
		for (int k = 0; k < columns; k++)
		{
			int previousColumn = glm::max(k - 1, 0);
			int nextColumn = glm::min(k + 1, WidthSegments);
			glm::vec3 radial = vertices[nextRow * columns + k].position - vertices[previousRow * columns + k].position;
			glm::vec3 across = vertices[i * columns + nextColumn].position - vertices[i * columns + previousColumn].position;
			glm::vec3 normal = glm::cross(radial, across);
			if (glm::length(normal) < 0.000001f)
			{
				normal = glm::vec3(0.0f, 0.0f, 1.0f);
			}
			else
			{
				normal = glm::normalize(normal);
			}
			if (normal.z < 0.0f)
			{
				normal = -normal;
			}
			vertices[i * columns + k].normal = normal;
		}
	}
}

void Fan::UpdatePanels(float openingAngle)
{
	if (std::fabs(openingAngle - lastOpeningAngle) < 0.01f)
	{
		return;
	}
	lastOpeningAngle = openingAngle;

	float openness = glm::clamp((openingAngle - MinOpening) / (MaxOpening - MinOpening), 0.0f, 1.0f);
	float creaseDepth = 0.10f * std::pow(1.0f - openness, 1.4f) + 0.012f * openness;
	const int panelCount = RibCount - 1;

	for (int panel = 0; panel < panelCount; panel++)
	{
		float startAngle = glm::radians(RibAngle(panel, openingAngle));
		float endAngle = glm::radians(RibAngle(panel + 1, openingAngle));
		float foldSign = (panel % 2 == 0) ? 1.0f : -1.0f;
		std::vector<Vertex>& vertices = panelVertices[panel];

		for (int i = 0; i <= RadialSegments; i++)
		{
			float t = static_cast<float>(i) / RadialSegments;
			float radius = glm::mix(InnerRadius, OuterRadius, t);
			for (int k = 0; k <= WidthSegments; k++)
			{
				float w = static_cast<float>(k) / WidthSegments;
				float angle = glm::mix(startAngle, endAngle, w);
				float fold = foldSign * creaseDepth * glm::sin(Pi * w) * (0.35f + 0.65f * t);
				float dome = 0.025f * openness * glm::sin(Pi * t);
				Vertex& vertex = vertices[i * (WidthSegments + 1) + k];
				vertex.position = glm::vec3(-glm::sin(angle) * radius,
					glm::cos(angle) * radius, fold + dome);
			}
		}

		RecalculateNormals(vertices);
		panelMeshes[panel].UpdateVertices(vertices);
	}
}

void Fan::Render(FanShader& shader, const glm::mat4& view, const glm::mat4& projection,
	const glm::mat4& root, float openingAngle)
{
	UpdatePanels(openingAngle);

	shader.SetTextured(true);
	for (Mesh& panel : panelMeshes)
	{
		shader.SetMatrices(root, view, projection);
		panel.Draw();
	}

	shader.SetTextured(false);
	shader.SetMatrices(root, view, projection);
	handleMesh.Draw();

	for (int rib = 0; rib < RibCount; rib++)
	{
		float angle = glm::radians(RibAngle(rib, openingAngle));
		glm::mat4 model = root * glm::rotate(glm::mat4(1.0f), angle, glm::vec3(0.0f, 0.0f, 1.0f));
		shader.SetMatrices(model, view, projection);
		ribMesh.Draw();
	}

	shader.SetMatrices(root, view, projection);
	pivotMesh.Draw();
}

void Fan::Delete()
{
	ribMesh.Delete();
	handleMesh.Delete();
	pivotMesh.Delete();
	for (Mesh& panel : panelMeshes)
	{
		panel.Delete();
	}
	panelMeshes.clear();
	panelVertices.clear();
	panelIndices.clear();
}
