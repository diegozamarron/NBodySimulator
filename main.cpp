#include <SFML/Window.hpp>

int main() {

    sf::Window window(sf::VideoMode(sf::VideoMode({800,600})), "My window");
    window.setFramerateLimit(60);

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }
        window.display();
    }

    return 0;
}