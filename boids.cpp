#include "flock.hpp"
#include "slider.hpp"
#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Color.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>
#include <SFML/Window/Mouse.hpp>

#define BOIDS 200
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

  // sliders
  float slidersPos = 100.f;
  float slidersDist = 85.f;
  Slider protectedRangeSlider(50.f, slidersPos, 0.f, 100.f, 25,
                              "Protected range: ");
  Slider visualRangeSlider(50.f, slidersPos + slidersDist * 1, 0.f, 200.f, 65,
                           "Visual range: ");
  Slider centeringFactorSlider(50.f, slidersPos + slidersDist * 2, 1.f, 10000.f,
                               5, "Centering factor: ");
  Slider avoidFactorSlider(50.f, slidersPos + slidersDist * 3, 1.f, 100.f, 1,
                           "Avoid factor: ");
  Slider matchingFactorSlider(50.f, slidersPos + slidersDist * 4, 1.f, 100.f, 1,
                              "Matching factor: ");

  // for fast forward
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

      protectedRangeSlider.handleEvent(window);
      visualRangeSlider.handleEvent(window);
      centeringFactorSlider.handleEvent(window);
      avoidFactorSlider.handleEvent(window);
      matchingFactorSlider.handleEvent(window);
    }

    flock.setProtectedRange(protectedRangeSlider.getSliderValue());
    flock.setVisualRange(visualRangeSlider.getSliderValue());
    flock.setCenteringFactor(centeringFactorSlider.getSliderValue() / 10000.f);
    flock.setAvoidFactor(avoidFactorSlider.getSliderValue() / 100.f);
    flock.setMatchingFactor(matchingFactorSlider.getSliderValue() / 100.f);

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

    protectedRangeSlider.draw(window);
    visualRangeSlider.draw(window);
    centeringFactorSlider.draw(window);
    avoidFactorSlider.draw(window);
    matchingFactorSlider.draw(window);

    window.display();
  }
}
