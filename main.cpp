#include <iostream>
#include <SFML/Graphics.hpp>
#include "Vector2D.h"
#include "Particle.h"
#include <vector>

static sf::CircleShape makeCircle(float radius = 0, sf::Vector2f position = {0,0}, sf::Color color = sf::Color::White);
static sf::Vector2f toSfml(const Vector2D& vector);
static Vector2D gravityFrom(const Particle &a, const Particle &b);
static Vector2D update(const Particle &a, const std::vector<Particle>& particles);
const double dt = 1.0/60.0;
constexpr double G = 1000;
constexpr double eps = 1;

int main() {


    sf::RenderWindow window(sf::VideoMode(sf::VideoMode({800,600})), "My window");
    window.setFramerateLimit(60);
    std::vector<Particle> particles;
    particles.emplace_back(Vector2D(254.5,336.5), Vector2D(20,35.30), 1000);
    particles.emplace_back(Vector2D(545.5,263.5), Vector2D(50,35.30), 1000);
    particles.emplace_back(Vector2D(400,300), Vector2D(-90,-70.60), 1000);
    sf::CircleShape circle = makeCircle(20, {0,0}, sf::Color::White);

    while (window.isOpen()) {

        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        for (Particle &p : particles) {
            p.setAcceleration(update(p,particles));
        }
        for (Particle &p : particles) {
            p.update(dt);
        }

        window.clear(sf::Color(20,20,20));

        for (Particle &p : particles) {
            circle.setPosition(toSfml(p.getPosition()));
            window.draw(circle);
        }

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

Vector2D gravityFrom(const Particle &a, const Particle &b) {
    Vector2D d = b.getPosition() - a.getPosition();
    double r = d.length();
    double s = sqrt(r*r + eps*eps);
    double strength = G * b.getMass() / (s*s*s);
    return d * strength;
}

Vector2D update(const Particle &a, const std::vector<Particle>& particles) {
    Vector2D totalAccel(0,0);
    for (const Particle &p : particles) {
        if (&p != &a) {
            totalAccel = totalAccel + gravityFrom(a, p);
        }
    }
    return totalAccel;
}
