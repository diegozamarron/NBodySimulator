#include <SFML/Graphics.hpp>
#include "Vector2D.h"
#include "Particle.h"

static sf::CircleShape makeCircle(float radius = 0, sf::Vector2f position = {0,0}, sf::Color color = sf::Color::White);
static sf::Vector2f toSfml(const Vector2D& vector);
void update(double dt, Particle & particle, sf::CircleShape & circle);

int main() {

    const double dt = 1.0/60.0;

    sf::RenderWindow window(sf::VideoMode(sf::VideoMode({800,600})), "My window");
    window.setFramerateLimit(60);

    Particle particle(Vector2D(0,0), Vector2D(100,100), 10);
    sf::CircleShape circle = makeCircle(20, toSfml(particle.getPosition()), sf::Color::White);

    while (window.isOpen()) {

        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        update(dt, particle, circle);

        window.clear(sf::Color::Black);
        window.draw(circle);
        window.display();
    }

    return 0;
}

sf::CircleShape makeCircle(const float radius, const sf::Vector2f position, const sf::Color color) {
    sf::CircleShape circle(radius);
    circle.setPosition(position);
    circle.setFillColor(color);
    circle.setOrigin({radius,radius});
    return circle;
}

sf::Vector2f toSfml(const Vector2D &vector) {
    return {static_cast<float>(vector.x), static_cast<float>(vector.y)};
}

void update(double dt, Particle & particle, sf::CircleShape & circle) {
    particle.update(dt);
    circle.setPosition(toSfml(particle.getPosition()));
}
