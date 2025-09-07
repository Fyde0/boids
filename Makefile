CXX = g++
LDFLAGS = -lsfml-system -lsfml-window -lsfml-graphics
SOURCES = boids.cpp
TARGET = boids

$(TARGET): $(SOURCES)
	$(CXX) $(SOURCES) $(LDFLAGS) -o $(TARGET)

clean:
	rm -f $(TARGET)
