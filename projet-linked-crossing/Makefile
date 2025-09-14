#Makefile Lars Clausen, Luca Gubelmann v3

CXX = g++
TARGET = projet
PKG_CONFIG = pkg-config

GTK_CFLAGS = $(shell $(PKG_CONFIG) gtkmm-4.0 --cflags)
GTK_LIBS   = $(shell $(PKG_CONFIG) gtkmm-4.0 --libs)

CXXFLAGS = -Wall -Wextra -std=c++17 -Ipublic -I. $(GTK_CFLAGS)

# Core object files
OBJS = projet.o \
       gui.o \
       graphic.o \
       jeu.o \
       chaine.o \
       mobile.o \
       tools.o \
       message.o

# Default target
all: $(TARGET)

# Link executable
$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $(TARGET) $(GTK_LIBS)


# Main project file
projet.o: projet.cc gui.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

# GUI components
gui.o: gui.cc gui.h graphic_gui.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

graphic.o: graphic.cc graphic_gui.h graphic.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Game logic
jeu.o: jeu.cc jeu.h mobile.h chaine.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

chaine.o: chaine.cc chaine.h tools.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

mobile.o: mobile.cc mobile.h tools.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Core utilities
tools.o: tools.cc tools.h graphic.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

public/message.o: message.cc message.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean rule
clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean

