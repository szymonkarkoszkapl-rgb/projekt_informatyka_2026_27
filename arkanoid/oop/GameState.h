#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <fstream>
#include <string>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"

struct BlockData
{
	float x, y;
	int hp;
};

class GameState
{
private:
	sf::Vector2f paddlePosition;
	sf::Vector2f ballPosition;
	sf::Vector2f ballVelocity;
	std::vector<BlockData> blocks;

public:
	void capture(const Paletka& paletka, const Pilka& pilka, const std::vector<Stone>& kamienie)
	{
		paddlePosition = { paletka.getX(), paletka.getY() };
		ballPosition = { pilka.getX(), pilka.getY() };
		ballVelocity = { pilka.getVx(), pilka.getVy() };

		blocks.clear();
		for (int i = 0; i < (int)kamienie.size(); i++)
		{
			BlockData data;
			data.x = kamienie[i].getPosition().x;
			data.y = kamienie[i].getPosition().y;
			data.hp = kamienie[i].getHP();
			blocks.push_back(data);
		}
	}

	bool saveToFile(const std::string& filename)
	{
		std::ofstream file(filename);
		if (!file.is_open())
			return false;

		file << "PADDLE " << paddlePosition.x << " " << paddlePosition.y << "\n";
		file << "BALL " << ballPosition.x << " " << ballPosition.y << " "
			<< ballVelocity.x << " " << ballVelocity.y << "\n";
		file << "BLOCKS_COUNT " << blocks.size() << "\n";

		for (int i = 0; i < (int)blocks.size(); i++)
		{
			file << blocks[i].x << " " << blocks[i].y << " " << blocks[i].hp << "\n";
		}

		file.close();
		return true;
	}

	bool loadFromFile(const std::string& filename)
	{
		std::ifstream file(filename);
		if (!file.is_open())
			return false;

		std::string label; // napisy pomocnicze: PADDLE, BALL, BLOCKS_COUNT

		if (!(file >> label >> paddlePosition.x >> paddlePosition.y))
			return false;

		if (!(file >> label >> ballPosition.x >> ballPosition.y >> ballVelocity.x >> ballVelocity.y))
			return false;

		int blocksCount;
		if (!(file >> label >> blocksCount))
			return false;

		blocks.clear();
		for (int i = 0; i < blocksCount; i++)
		{
			BlockData data;
			file >> data.x >> data.y >> data.hp;
			blocks.push_back(data);
		}

		file.close();
		return true;
	}

	void apply(Paletka& paletka, Pilka& pilka, std::vector<Stone>& kamienie, sf::Vector2f rozmiarBloku)
	{
		paletka.setPosition(paddlePosition);
		pilka.reset(ballPosition, ballVelocity);

		kamienie.clear();
		for (int i = 0; i < (int)blocks.size(); i++)
		{
			kamienie.emplace_back(sf::Vector2f(blocks[i].x, blocks[i].y), rozmiarBloku, blocks[i].hp);
		}
	}
};
