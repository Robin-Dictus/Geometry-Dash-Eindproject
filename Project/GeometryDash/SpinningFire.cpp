#include "pch.h"
#include "SpinningFire.h"
#include "SVGParser.h"
#include "Level.h"
#include "Texture.h"

SpinningFire::SpinningFire(const Vector2f& position, int id, const std::string& svgPath)
	: Obstacle(position, "", id)
	, m_pRotationVector{ new Vector2f{ 0.f, 0.f } }
{
	std::vector<std::vector<Vector2f>> vertices{};

	SVGParser::GetVerticesFromSvgFile(svgPath, vertices);

	m_OriginalVertices = vertices[0];
}

SpinningFire::~SpinningFire()
{
	delete m_pRotationVector;
}

Vector2f* SpinningFire::GetRotation()
{
	return m_pRotationVector;
}

void SpinningFire::Draw() const
{
	glPushMatrix();
	{
		glTranslatef(GetPosition()->x + GetTexture()->GetWidth() / 2.f, GetPosition()->y + GetTexture()->GetHeight() / 2.f, 0.f);

		glRotatef(m_pRotationVector->x, 0.f, 0.f, 1.f);

		glTranslatef(-GetTexture()->GetWidth() / 2.f, -GetTexture()->GetHeight() / 2.f, 0.f);

		GetTexture()->Draw();
	}
	glPopMatrix();

	//utils::DrawPolygon(GetVertices());
}

void SpinningFire::Update(float deltaTime)
{
	UpdateRotatedVertices();
}

void SpinningFire::UpdateRotatedVertices()
{
	std::vector<Vector2f> bounds{};

	const float theta{ m_pRotationVector->x * (utils::g_Pi / 180.f) };
	const float cosine{ cosf(theta) };
	const float sine{ sinf(theta) };

	const float width{ GetTexture()->GetWidth() };
	const float height{ GetTexture()->GetHeight() };

	float centerX{ GetPosition()->x + width / 2.f};
	float centerY{ GetPosition()->y + height / 2.f };

	for (const Vector2f& vertex : m_OriginalVertices)
	{
		const float rx{ vertex.x * cosine - vertex.y * sine };
		const float ry{ vertex.x * sine + vertex.y * cosine };
		bounds.push_back(Vector2f{ centerX + rx, centerY + ry });
	}

	SetVertices(bounds);
}