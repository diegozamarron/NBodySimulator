#include <SFML/Graphics.hpp>
#include "Vector2D.h"
#include "Particle.h"
#include <vector>
#include "Constants.h"
#include "DirectSolver.h"

static sf::CircleShape makeCircle(float radius = 0, sf::Vector2f position = {0,0}, sf::Color color = sf::Color::White);
static sf::Vector2f toSfml(const Vector2D& vector);
void init(std::vector<Particle> &particles);
static bool paused = false;

int main() {

    sf::ContextSettings settings;
    settings.antiAliasingLevel = 8;

    sf::RenderWindow window(sf::VideoMode({800,600}), "My window", sf::Style::Default, sf::State::Windowed, settings);
    window.setFramerateLimit(60);
    std::vector<Particle> particles;
    init(particles);
    sf::CircleShape circle = makeCircle(20, {0,0}, sf::Color::White);
    DirectSolver solver;


    while (window.isOpen()) {

        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
            if (const auto *key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->code == sf::Keyboard::Key::Space) {
                    paused = !paused;
                }
                if (key->code == sf::Keyboard::Key::R) {
                    init(particles);
                }
            }
        }
        if (!paused) {
            solver.computeAccelerations(particles);
            for (Particle &p : particles) {
                p.update(dt);
            }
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
    sf::CircleShape circle(radius, 100);
    circle.setPosition(position);
    circle.setFillColor(color);
    circle.setOrigin({radius,radius});
    return circle;
}

sf::Vector2f toSfml(const Vector2D &vector) {
    return {static_cast<float>(vector.x), static_cast<float>(vector.y)};
}

void init(std::vector<Particle> &particles) {
    particles.clear();
    particles.emplace_back(Vector2D{400,300},Vector2D{0,0},1000);
    particles.emplace_back(Vector2D{550,300},Vector2D{0,80},1);
}
