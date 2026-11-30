#pragma once

#include <SFML/Graphics.hpp>
#include "world.h"

class Game
{
public:
	Game();									// Constructor
	void run();								// Main game loop
		
private:
	void processEvents();					// Handle user input and window events
	void update();
	void render();							// Render the game (world, player, UI, etc.)
	void drawMaterialUI();					// Draw the user interface (FPS, brush size, selected material/tile, etc.)
	
	sf::Vector2f getMouseGamePosition() const;

	sf::RenderWindow m_window;
	World m_world;

	MaterialType m_selectedMaterial = MaterialType::Sand;		// Currently selected material for painting in the world (default to sand)
	sf::Font m_font;
	sf::Text m_fpsText;

	sf::Text m_debugText;

	bool m_showFps = true;
	bool m_showDebug = false;

	float m_fps = 0.f;						// Current frames per second

	sf::Clock m_clock;						// SFML clock for measuring frame time

	bool m_isRunning = true;				// Flag to indicate if the game is running

	int m_brushSize = 4;					// Size of the brush for painting materials in the world

	const static int WINDOW_WIDTH = 1920;
	const static int WINDOW_HEIGHT = 1080;

	const static int GAME_WIDTH = 320;
	const static int GAME_HEIGHT = 180;

	const static int CELL_SIZE = 1;

	const sf::Color BACKGROUND_COLOR = sf::Color(0, 20, 125);
	sf::RenderTexture m_gameTexture;
};