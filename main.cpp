#include "ComplexPlane.h"

#include <SFML/Graphics.hpp>
#include <iostream>
#include <complex>

using namespace sf;
using namespace std;

int main()

{

	int width = VideoMode::getDesktopMode().width / 2;
	int height = VideoMode::getDesktopMode().height / 2;

	VideoMode vm(width, height);
	RenderWindow window(vm, "Mandelbrot Set", Style::Default);

	ComplexPlane plane(width, height);

	Font font;
	font.loadFromFile("Minecraft.ttf");

	Text text;
	text.setFont(font);
	text.setCharacterSize(24);
	text.setFillColor(Color::White);
	text.setString("Hello");

	while (window.isOpen())
	{
		Event event;

		while (window.pollEvent(event))
		{
			if (event.type == Event::Closed)
			{
				window.close();
			}

			if (event.type == sf::Event::MouseButtonPressed)
			{
				if (event.mouseButton.button == sf::Mouse::Left)
				{
					plane.zoomIn();
					plane.setCenter(Vector2i(event.mouseButton.x, event.mouseButton.y));
				}

				if (event.mouseButton.button == sf::Mouse::Right)
				{
					plane.zoomOut();
					plane.setCenter(Vector2i(event.mouseButton.x, event.mouseButton.y));
				}
			}

			if (event.type == Event::MouseMoved)
			{
				plane.setMouseLocation(Vector2i(event.mouseMove.x, event.mouseMove.y));
			}
		}

		if (Keyboard::isKeyPressed(Keyboard::Escape))
		{
			window.close();
		}

		plane.updateRender();
		plane.loadText(text);

		window.clear();
		window.draw(plane);
		window.draw(text);
		window.display();

	}




}