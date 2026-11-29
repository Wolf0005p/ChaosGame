// CISP 400 Chaos game - Solo projet cby Volodymyr Muzyka

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <sstream>
#include <vector>
#include <cstdlib>   // rand, srand
#include <ctime>     // time

using namespace sf;
using namespace std;

int main()
{
	VideoMode vm(1920, 1080);
	RenderWindow window(vm, "Chaos Game!!", Style::Default);

	srand(time(0));  // NEW: seed the random number generator

	vector<Vector2f> vertices;
	vector<Vector2f> points;

	// NEW: font and text for instructions
	Font font;
	if (!font.loadFromFile("DejaVuSans.ttf"))
	{
		cout << "Could not load font" << endl;
		return 1;
	}
	Text text;
	text.setFont(font);
	text.setCharacterSize(32);
	text.setFillColor(Color::White);
	text.setPosition(20, 20);

	while (window.isOpen())
	{
		/* Handle the players input */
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
					cout << "mouse x: " << event.mouseButton.x << endl;
					cout << "mouse y: " << event.mouseButton.y << endl;

					if (vertices.size() < 3)
					{
						vertices.push_back(Vector2f(event.mouseButton.x, event.mouseButton.y));
					}
					else if (points.size() == 0)
					{
						// NEW: fourth click is the starting point
						points.push_back(Vector2f(event.mouseButton.x, event.mouseButton.y));
					}
				}
			}
		}
		if (Keyboard::isKeyPressed(Keyboard::Escape))
		{
			window.close();
		}

		/* Update */

		// NEW: change the instructions depending on progress
		if (vertices.size() < 3)
			text.setString("Click any 3 points to make the triangle's corners (" +
			               to_string(vertices.size()) + "/3)");
		else if (points.size() == 0)
			text.setString("Now click a 4th point to start the algorithm");
		else
			text.setString("Chaos Game running! Press Esc to quit");

		if (points.size() > 0)
		{
			// NEW: generate many points per frame so the fractal appears fast
			for (int i = 0; i < 20; i++)
			{
				int r = rand() % 3;                  // random vertex 0, 1, or 2
				Vector2f last = points.back();       // most recent point
				Vector2f next((last.x + vertices[r].x) / 2,
				              (last.y + vertices[r].y) / 2);  // midpoint
				points.push_back(next);
			}
		}

		/* Draw */
		window.clear();
		window.draw(text);  // NEW

		for (int i = 0; i < vertices.size(); i++)
		{
			RectangleShape rect(Vector2f(10, 10));
			rect.setPosition(Vector2f(vertices[i].x, vertices[i].y));
			rect.setFillColor(Color::Blue);
			window.draw(rect);
		}

		// NEW: draw all the generated points
		RectangleShape dot(Vector2f(2, 2));
		dot.setFillColor(Color::White);
		for (int i = 0; i < points.size(); i++)
		{
			dot.setPosition(points[i]);
			window.draw(dot);
		}

		window.display();
	}
}