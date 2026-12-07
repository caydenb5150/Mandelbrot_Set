#ifndef COMPLEXPLANE_H_INCLUDED
#define COMPLEXPLANE_H_INCLUDED
#include <SFML/Graphics.hpp>
#include <iostream>
#include <complex>
#include <sstream>
#include <cmath>

using namespace std;
using namespace sf;

const unsigned int Max_Iter = 64;
const float Base_Width = 4.0f;
const float Base_Height = 4.0f;
const float Base_Zoom = 0.5f;

enum class State{CALCULATING, DISPLAYING};

class ComplexPlane : public Drawable
{
public:
	ComplexPlane(int pixelWidth, int pixelHeight);
	void draw(RenderTarget& target, RenderStates states) const;
	void zoomIn();
	void zoomOut();
	void setCenter(Vector2i mousePixel);
	void setMouseLocation(Vector2i mousePixel);
	void loadText(Text& text);
	void updateRender();

private:
	VertexArray vArray;
	State state;
	Vector2f mouseLocation;
	Vector2i pixelSize;
	Vector2f planeCenter;
	Vector2f planeSize;
	int zoomCount;
	float aspectRatio;

	int countIterations(Vector2f coord);
	void iterationsToRGB(size_t count, Uint8& r, Uint8& g, Uint8& b);
	Vector2f mapPixeltoCoords(Vector2i mousePixel);
};

#endif