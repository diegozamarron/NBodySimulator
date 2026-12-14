#include <iostream>
#include <SFML/Graphics.hpp>
#include "Vector2D.h"
#include "Particle.h"

static sf::CircleShape makeCircle(float radius = 0, sf::Vector2f position = {0,0}, sf::Color color = sf::Color::White);
static sf::Vector2f toSfml(const Vector2D& vector);
void update(double dt, Particle & particle, sf::CircleShape & circle);
Vector2D gravityFrom(const Particle &a, const Particle &b);
const double dt = 1.0/60.0;
constexpr double G = 1000;
constexpr double eps = 10;

int main() {


    sf::RenderWindow window(sf::VideoMode(sf::VideoMode({800,600})), "My window");
    window.setFramerateLimit(60);

    Particle sun(Vector2D(400,300), Vector2D(0,0), 1000);
    sf::CircleShape sunCirc = makeCircle(20, toSfml(sun.getPosition()), sf::Color::White);
    Particle planet(Vector2D(550,300), Vector2D(0,0), 1);
    sf::CircleShape planetCirc = makeCircle(20, toSfml(planet.getPosition()), sf::Color::White);

    while (window.isOpen()) {

        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        sun.setAcceleration(gravityFrom(sun, planet));
        planet.setAcceleration(gravityFrom(planet, sun));
        update(dt, sun, sunCirc);
        update(dt, planet, planetCirc);


        window.clear(sf::Color::Black);

        window.draw(sunCirc);
        window.draw(planetCirc);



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

Vector2D gravityFrom(const Particle &a, const Particle &b) {
    Vector2D d = b.getPosition() - a.getPosition();
    double r = d.length();
    double s = sqrt(r*r + eps*eps);
    double strength = G * b.getMass() / (s*s*s);
    return d * strength;
}
