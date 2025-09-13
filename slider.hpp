#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Color.hpp>
#include <SFML/Window/Mouse.hpp>
#include <algorithm>

class Slider {
public:
  // need to init font here
  Slider(float x, float y, float min, float max, float defaultVal,
         std::string label = "", sf::Color color = sf::Color(166, 227, 161))
      : xCord(x), yCord(y), barWidth(350), barHeight(35), minValue(min),
        maxValue(max), sliderValue(0), font("open-sans.regular.ttf"),
        text(font, "", 32) {

    sliderLabel = label;

    border.setSize({barWidth, barHeight});
    border.setPosition({xCord, yCord});
    border.setFillColor(sf::Color::Transparent);
    border.setOutlineColor(sf::Color::White);
    border.setOutlineThickness(2.f);

    fill.setSize({0.f, barHeight});
    fill.setPosition({xCord, yCord});
    fill.setFillColor(color);

    text.setFillColor(sf::Color::White);
    text.setOutlineColor(sf::Color::Black);
    text.setOutlineThickness(2.f);
    text.setPosition({xCord, yCord - 40});

    minValue = min;
    maxValue = max;
    sliderValue = std::clamp(defaultVal, minValue, maxValue);
    updateFill();

    isDragging = false;
  }

  void handleEvent(const sf::RenderWindow &window) {
    sf::Vector2i mousePos = sf::Mouse::getPosition(window);
    bool leftPressed = sf::Mouse::isButtonPressed(sf::Mouse::Button::Left);
    // if mouse is inside start dragging
    if (!isDragging && leftPressed &&
        border.getGlobalBounds().contains(
            {static_cast<float>(mousePos.x), static_cast<float>(mousePos.y)})) {
      isDragging = true;
    }
    // update value if dragging
    if (isDragging) {
      float clampedX =
          std::clamp(static_cast<float>(mousePos.x), xCord, xCord + barWidth);
      float t = (clampedX - xCord) / barWidth;
      sliderValue = minValue + t * (maxValue - minValue);
      updateFill();
    }
    // stop dragging when releasing button
    if (isDragging && !leftPressed) {
      isDragging = false;
    }
  }

  float getSliderValue() const { return sliderValue; }

  void draw(sf::RenderWindow &window) {
    std::ostringstream str;
    str << std::fixed << std::setprecision(2) << sliderValue;
    text.setString(sliderLabel + str.str());
    window.draw(border);
    window.draw(fill);
    window.draw(text);
  }

private:
  void updateFill() {
    float t = (sliderValue - minValue) / (maxValue - minValue);
    fill.setSize({barWidth * t, barHeight});
  }

  sf::RectangleShape border;
  sf::RectangleShape fill;
  sf::Font font;
  sf::Text text;
  std::string sliderLabel;

  float xCord, yCord;
  float barWidth, barHeight;

  float minValue, maxValue;
  float sliderValue;
  bool isDragging;
};
