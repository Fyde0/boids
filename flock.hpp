// Learned from:
// https://people.ece.cornell.edu/land/courses/ece4760/labs/s2021/Boids/Boids.html

#include <cmath>
#include <cstdlib>
#include <ctime>
#include <random>
#include <vector>

struct Boid {
  float x, y;   // position
  float vx, vy; // velocity
};

class Flock {
public:
  // amount of boids, bounds width, bounds height
  Flock(int n, int w, int h) {
    width = w;
    height = h;

    // use current time to seed rng
    // you can set a seed manually to get the same behaviour
    // using fancy distribution for floats cause it's easier
    std::mt19937 rng(time(nullptr));
    std::uniform_real_distribution<float> randSpeed(-2.5f, 2.5f);

    for (int i = 0; i < n; i++) {
      Boid b;
      b.x = rng() % width;
      b.y = rng() % height;
      b.vx = randSpeed(rng);
      b.vy = randSpeed(rng);
      boids.push_back(b);
    }
  }

  void update() {
    for (auto &boid : boids) {
      float xpos_avg = 0, ypos_avg = 0;
      float xvel_avg = 0, yvel_avg = 0;
      float close_dx = 0, close_dy = 0;
      int neighboring_boids = 0;

      // loop through the other boids
      for (const auto &other : boids) {
        if (&boid == &other)
          continue;

        // check how far it is
        float dx = boid.x - other.x;
        float dy = boid.y - other.y;

        // if it can see it, steer away from it
        if (std::abs(dx) < visualRange && std::abs(dy) < visualRange) {
          // I think we square both sides to avoid doing square roots?
          float dist2 = dx * dx + dy * dy;

          if (dist2 < protectedRange * protectedRange) {
            // sum all distances to near boids
            // used later for avoidance
            close_dx += dx;
            close_dy += dy;
          } else if (dist2 < visualRange * visualRange) {
            // same thing but with position and speed
            // we want to match neighboring boids
            // used later for cohesion
            xpos_avg += other.x;
            ypos_avg += other.y;
            xvel_avg += other.vx;
            yvel_avg += other.vy;
            neighboring_boids++;
          }
        }
      }

      if (neighboring_boids > 0) {
        // alignment
        // "each boid attempts to match the velocity of other boids"
        xvel_avg /= neighboring_boids;
        yvel_avg /= neighboring_boids;
        boid.vx += (xvel_avg - boid.vx) * matchingFactor;
        boid.vy += (yvel_avg - boid.vy) * matchingFactor;

        // cohesion
        // "each boid steers gently toward the center of mass of other boids"
        xpos_avg /= neighboring_boids;
        ypos_avg /= neighboring_boids;
        boid.vx += (xpos_avg - boid.x) * centeringFactor;
        boid.vy += (ypos_avg - boid.y) * centeringFactor;
      }

      // separation
      // "each boid attempts to avoid running into other boids"
      boid.vx += close_dx * avoidFactor;
      boid.vy += close_dy * avoidFactor;

      if (wrap) {
        // if wrap is enabled teleport boids on the other side
        // when they hit a border
        if (boid.x < 0.f) {
          boid.x += width;
        } else if (boid.x > width) {
          boid.x -= width;
        }
        if (boid.y < 0.f) {
          boid.y += height;
        } else if (boid.y > height) {
          boid.y -= height;
        }
      } else {
        // otherwise use normal edge avoidance
        if (boid.x < margin)
          boid.vx += turnFactor;
        if (boid.x > width - margin)
          boid.vx -= turnFactor;
        if (boid.y < margin)
          boid.vy += turnFactor;
        if (boid.y > height - margin)
          boid.vy -= turnFactor;
      }

      // speed limits
      float speed = std::sqrt(boid.vx * boid.vx + boid.vy * boid.vy);
      if (speed < minSpeed) {
        boid.vx = (boid.vx / speed) * minSpeed;
        boid.vy = (boid.vy / speed) * minSpeed;
      }
      if (speed > maxSpeed) {
        boid.vx = (boid.vx / speed) * maxSpeed;
        boid.vy = (boid.vy / speed) * maxSpeed;
      }

      // update position
      boid.x += boid.vx;
      boid.y += boid.vy;
    }
  }

  std::vector<Boid> &getBoids() { return boids; }

  // called when the window is resized
  // TODO handle boids outside of window
  void setBounds(int w, int h) {
    width = w;
    height = h;
  }

  void toggleWrap() { wrap = !wrap; }

  void setProtectedRange(float pRange) { protectedRange = pRange; }
  void setVisualRange(float vRange) { visualRange = vRange; }
  void setCenteringFactor(float cFactor) { centeringFactor = cFactor; }
  void setAvoidFactor(float aFactor) { avoidFactor = aFactor; }
  void setMatchingFactor(float mFactor) { matchingFactor = mFactor; }

private:
  std::vector<Boid> boids;
  int width, height;

  float wrap = true;

  // parameters
  float turnFactor = 0.2;
  float visualRange = 65.0;
  float protectedRange = 25.0;
  float centeringFactor = 0.0005;
  float avoidFactor = 0.005;
  float matchingFactor = 0.05;
  float maxSpeed = 3.0;
  float minSpeed = 2.0;
  float margin = 50.0;
};