#include <SFML/Graphics.hpp>

static sf::CircleShape makeCircle(float radius = 0, sf::Vector2f position = {0,0}, sf::Color color = sf::Color::White);

int main() {

    sf::RenderWindow window(sf::VideoMode(sf::VideoMode({800,600})), "My window");
    window.setFramerateLimit(60);

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        window.clear(sf::Color::Black);

        sf::CircleShape circle = makeCircle(50.f);
        sf::CircleShape circle2 = makeCircle(50.f, {400,300});

        window.draw(circle);
        window.draw(circle2);

        window.display();
    }

    return 0;
}

sf::CircleShape makeCircle(const float radius, const sf::Vector2f position, const sf::Color color) {
    sf::CircleShape circle(radius);
    circle.setPosition(position);
    circle.setFillColor(color);
    circle.setOrigin({radius, radius});
    return circle;
}