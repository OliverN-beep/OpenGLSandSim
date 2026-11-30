#include "game.h"

#include <iostream>

// Constructor to initialise the game
Game::Game():
	m_window(sf::VideoMode({ WINDOW_WIDTH, WINDOW_HEIGHT }), "OpenGL Sand Simulation", sf::State::Windowed),
	m_world(GAME_WIDTH / CELL_SIZE, GAME_HEIGHT / CELL_SIZE, CELL_SIZE),
	m_fpsText(m_font),
	m_debugText(m_font)
{
	m_window.setFramerateLimit( 60 );
	if (!m_font.openFromFile("fonts/monospace_medium.ttf"))
	{
		std::cerr << "Could not load font" << std::endl;
	}

	m_fpsText.setFillColor(sf::Color::White);
	m_fpsText.setPosition({ WINDOW_WIDTH - 150, 50 });

	if (!m_gameTexture.resize({ GAME_WIDTH, GAME_HEIGHT }))
	{
		printf("failed to create render texture\n");
	}

	m_gameTexture.setSmooth(false);
}

void Game::run()
{
	while (m_window.isOpen())
	{
		processEvents();

		float dt = m_clock.restart().asSeconds();
		m_fps = dt > 0.f ? 1.f / dt : 0.f;
		update();
		render();
	}
}

void Game::processEvents()
{
	while (const std::optional<sf::Event> event = m_window.pollEvent())
	{
		if (event->is<sf::Event::Closed>())
		{
			m_window.close();
		}

		if (event->is<sf::Event::MouseWheelScrolled>())
		{
			auto scroll = event->getIf<sf::Event::MouseWheelScrolled>();

			m_brushSize += static_cast<int>(scroll->delta);

			if (m_brushSize < 1) m_brushSize = 1;
			if (m_brushSize > 20) m_brushSize = 20;
		}

		if (event->is<sf::Event::KeyPressed>())
		{
			auto keyEvent = event->getIf<sf::Event::KeyPressed>();

			if (keyEvent->code == sf::Keyboard::Key::Escape)
			{
				m_window.close();
			}

			switch (keyEvent->code)
			{
			case sf::Keyboard::Key::Num1: m_selectedMaterial = MaterialType::Sand; break;
			case sf::Keyboard::Key::Num2: m_selectedMaterial = MaterialType::Water; break;
			case sf::Keyboard::Key::Num3: m_selectedMaterial = MaterialType::Stone; break;
			case sf::Keyboard::Key::Num4: m_selectedMaterial = MaterialType::Oil; break;
			case sf::Keyboard::Key::Num5: m_selectedMaterial = MaterialType::Fire; break;
			case sf::Keyboard::Key::Num6: m_selectedMaterial = MaterialType::Smoke; break;
			case sf::Keyboard::Key::Num7: m_selectedMaterial = MaterialType::Snow; break;
			case sf::Keyboard::Key::Num8: m_selectedMaterial = MaterialType::Wood; break;
			case sf::Keyboard::Key::Num9: m_selectedMaterial = MaterialType::Salt; break;
			}
		}
	}
}

void Game::update()
{
	sf::Vector2f mouse = getMouseGamePosition();
	if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
	{
		int xCell = static_cast<int>(mouse.x) / CELL_SIZE;
		int yCell = static_cast<int>(mouse.y) / CELL_SIZE;
		m_world.paintCircle(xCell, yCell, m_brushSize, m_selectedMaterial);
	}

	m_world.update();
}

void Game::render()
{
	m_gameTexture.clear(BACKGROUND_COLOR);

	m_world.draw(m_gameTexture);

	float brushRadius = static_cast<float>(m_brushSize * CELL_SIZE);
	sf::CircleShape brush(brushRadius);
	brush.setFillColor(sf::Color::Transparent);
	brush.setOutlineColor(sf::Color::White);
	brush.setOutlineThickness(1.f);
	sf::Vector2f mouse = getMouseGamePosition();
	brush.setPosition({ mouse.x - brushRadius, mouse.y - brushRadius });
	m_gameTexture.draw(brush);

	drawMaterialUI();

	// Finalise game texture
	m_gameTexture.display();

	m_window.clear();

	sf::Sprite gameSprite(m_gameTexture.getTexture());

	gameSprite.setScale({ static_cast<float>(WINDOW_WIDTH / GAME_WIDTH), static_cast<float>(WINDOW_HEIGHT / GAME_HEIGHT) });

	m_window.draw(gameSprite);

	m_fpsText.setString("FPS: " + std::to_string(static_cast<int>(m_fps)));
	m_window.draw(m_fpsText);

	m_window.display();
}

void Game::drawMaterialUI()
{
	const int size = 8;
	const int padding = 3;

	for (int i = 1; i < static_cast<int>(MaterialType::COUNT); ++i)
	{
		MaterialType material = static_cast<MaterialType>(i);
		sf::RectangleShape swatch({ static_cast<float>(size), static_cast<float>(size) });
		swatch.setFillColor(g_materials[i].colour);
		swatch.setPosition({ static_cast<float>(padding + (i - 1) * (size + padding)), static_cast<float>(padding) });

		if (material == m_selectedMaterial)
		{
			swatch.setOutlineColor(sf::Color::White);
			swatch.setOutlineThickness(1.f);
		}

		m_gameTexture.draw(swatch);
	}
}

sf::Vector2f Game::getMouseGamePosition() const
{
	sf::Vector2i mouse = sf::Mouse::getPosition(m_window);

	float scaleX = static_cast<float>(WINDOW_WIDTH) / GAME_WIDTH;
	float scaleY = static_cast<float>(WINDOW_HEIGHT) / GAME_HEIGHT;

	return { mouse.x / scaleX, mouse.y / scaleY };
}