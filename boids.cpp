#include "flock.hpp"
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>

#define BOIDS 100
#define BOID_RADIUS 6
#define DEFAULT_WINDOW_WIDTH 1280
#define DEFAULT_WINDOW_HEIGHT 720
#define FPS_LIMIT 60

int main() {

  // create window
  sf::RenderWindow window(
      sf::VideoMode({DEFAULT_WINDOW_WIDTH, DEFAULT_WINDOW_HEIGHT}), "Boids");
  window.setFramerateLimit(FPS_LIMIT);

  // create view area
  sf::FloatRect viewArea(
      sf::Vector2f(0, 0),
      sf::Vector2f(DEFAULT_WINDOW_WIDTH, DEFAULT_WINDOW_HEIGHT));
  window.setView(sf::View(viewArea));

  // create flock of boids
  Flock flock(BOIDS, DEFAULT_WINDOW_WIDTH, DEFAULT_WINDOW_HEIGHT);

  // a circle with 3 points is a triangle
  sf::CircleShape shape(BOID_RADIUS, 3);
  shape.setFillColor(sf::Color::White);
  shape.setScale({1.f, 2.f});
  shape.setOrigin({BOID_RADIUS, BOID_RADIUS});

  int loops = 1;

  while (window.isOpen()) {
    while (const std::optional event = window.pollEvent()) {
      // close window on closed event
      if (event->is<sf::Event::Closed>()) {
        window.close();
      }

      if (const auto *resized = event->getIf<sf::Event::Resized>()) {
        // keep the view as big as the window
        viewArea.position = sf::Vector2f(0, 0);
        viewArea.size = sf::Vector2f(resized->size.x, resized->size.y);
        window.setView(sf::View(viewArea));
        flock.setBounds(resized->size.x, resized->size.y);
      }

      // press R to reset
      if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::R)) {
        flock = Flock(BOIDS, viewArea.size.x, viewArea.size.y);
        // sleep for basic debouncing
        sf::sleep(sf::milliseconds(200));
      }

      // press S for fast forward
      if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) {
        if (loops == 1) {
          loops = 10;
        } else {
          loops = 1;
        }
        sf::sleep(sf::milliseconds(200));
      }

      // press W for toggle wrap
      if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) {
        flock.toggleWrap();
        sf::sleep(sf::milliseconds(200));
      }
    }

    // calculate new positions and speeds
    for (int i = 0; i < loops; ++i) {
      flock.update();
    }

    // draw boids on window
    window.clear(sf::Color::Black);
    for (const auto &boid : flock.getBoids()) {
      // get angle in radians based on speed and convert to degrees
      float angle = std::atan2(boid.vy, boid.vx) * 180.f / 3.14159265f;
      // +90 offset to make the triangle face the right way
      shape.setRotation(sf::degrees(angle + 90));
      shape.setPosition(sf::Vector2f(boid.x, boid.y));
      window.draw(shape);
    }
    window.display();
  }
}
