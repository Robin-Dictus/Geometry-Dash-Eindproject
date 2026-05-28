#pragma once

class Level;

class ForegroundManager final
{
public:
	explicit ForegroundManager(Level* pLevel);

private:
	Level* m_pLevel{};

	void AddColors();

	void LoadNewFgColor(std::stringstream& ss);
	void AddNewFgColor(const Color4f& color, int id);
};