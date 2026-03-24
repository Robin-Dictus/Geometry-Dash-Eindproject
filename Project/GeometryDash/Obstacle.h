#pragma once
#include "Vector2f.h"
#include "utils.h"
#include <vector>

class Player;
class Texture;

class Obstacle
{
public:
	Obstacle(const Vector2f& position, const std::string& path);
	Obstacle(float x, float y, const std::string& path);
	~Obstacle();

	void SetVertices(std::vector<Vector2f>& vertices);
	void SetTexture(Texture* texture);
	void SetPosition(const Vector2f& position);

	bool IsColliding(Player* player) const;
	Vector2f GetPosition() const;
	
	void Draw() const;
	virtual void Update(float deltaTime);

private:
	Vector2f m_Position{};
	std::vector<Vector2f> m_Vertices{};
	utils::HitInfo m_HitInfo{};

	float m_OffsetToCamX{};
	float m_OffsetToCamY{};

	Texture* m_pTexture{};
};

