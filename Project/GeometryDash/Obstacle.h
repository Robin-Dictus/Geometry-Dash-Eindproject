#pragma once
#include "Vector2f.h"
#include "utils.h"
#include <vector>

class Player;
class Texture;

class Obstacle
{
public:
	explicit Obstacle(const Vector2f& position, const std::string& path, int id = 0);
	explicit Obstacle(float x, float y, const std::string& path, int id = 0);
	virtual ~Obstacle();

	virtual void UpdateVertices();
	void SetVertices(std::vector<Vector2f>& vertices, bool updateWithPosition = false);
	void SetTexture(Texture* texture);
	void SetPosition(const Vector2f& position);

	virtual bool IsColliding(Player* player) const;
	Vector2f* GetPosition() const;
	Texture* GetTexture() const;
	std::vector<Vector2f> GetVertices() const;
	
	virtual Rectf GetRect() const;
	int GetID() const;

	virtual void Reset();
	
	virtual void Draw() const;
	virtual void Update(float deltaTime);

private:
	int m_Id{};

	Vector2f* m_Position{};
	std::vector<Vector2f> m_Vertices{};
	utils::HitInfo m_HitInfo{};

	Texture* m_pTexture{};
};

