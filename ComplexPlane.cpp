#include "ComplexPlane.h"

using namespace std;
using namespace sf;

ComplexPlane::ComplexPlane(int pixelWidth, int pixelHeight) : pixelSize(pixelWidth, pixelHeight)
{
	aspectRatio = static_cast<float>(pixelHeight) / static_cast<float>(pixelWidth);
	planeCenter = { 0, 0 };
	planeSize = { Base_Width, Base_Height * aspectRatio };
	zoomCount = 0;
	state = State::CALCULATING;
	vArray = VertexArray(PrimitiveType::Points, pixelWidth * pixelHeight);
}

void ComplexPlane::draw(RenderTarget& target, RenderStates states) const
{
	target.draw(vArray);
}

void ComplexPlane::zoomIn()
{
	zoomCount++;
	float x = Base_Width * pow(Base_Zoom, zoomCount);
	float y = Base_Height * aspectRatio * pow(Base_Zoom, zoomCount);
	planeSize = { x, y };
	state = State::CALCULATING;
}

void ComplexPlane::zoomOut()
{
	zoomCount--;
	float x = Base_Width * pow(Base_Zoom, zoomCount);
	float y = Base_Height * aspectRatio * pow(Base_Zoom, zoomCount);
	planeSize = { x, y };
	state = State::CALCULATING;
}

void ComplexPlane::setCenter(Vector2i mousePixel)
{
	planeCenter = ComplexPlane::mapPixeltoCoords(mousePixel);
	state = State::CALCULATING;
}

void ComplexPlane::setMouseLocation(Vector2i mousePixel)
{
	mouseLocation = ComplexPlane::mapPixeltoCoords(mousePixel);
}

void ComplexPlane::loadText(Text& text)
{
	stringstream sm;
	sm << "Mandelbrot Set" << endl;
	sm << "Center: (" << planeCenter.x << "," << planeCenter.y << ")" << endl;
	sm << "Cursor: (" << mouseLocation.x << "," << mouseLocation.y << ")" << endl;
	sm << "Left-click to Zoom in" << endl;
	sm << "Right-click to Zoon out" << endl;
	text.setString(sm.str());
}

void ComplexPlane::updateRender()
{
	if (state == State::CALCULATING)
	{
		for (int i = 0; i < pixelSize.y; i++)
		{
			for (int j = 0; j < pixelSize.x; j++)
			{
				vArray[j + i * pixelSize.x].position = { (float)j, (float)i };
				Vector2f coord = ComplexPlane::mapPixeltoCoords(Vector2i(j, i));
				int iterations = ComplexPlane::countIterations(coord);

				Uint8 r, g, b;
				ComplexPlane::iterationsToRGB(iterations, r, g, b);
				vArray[j + i * pixelSize.x].color = { r,g,b };
			}
		}
		state = State::DISPLAYING;
	}
}

int ComplexPlane::countIterations(Vector2f coord)
{
	complex<double> c(coord.x, coord.y);
	complex<double> z(0, 0);
	int i = 0;
	while (abs(z) < 2.0 && i < Max_Iter)
	{
		z = z * z + c;
		i++;
	}
	return i;
}

void ComplexPlane::iterationsToRGB(size_t count, Uint8& r, Uint8& g, Uint8& b)
{
	if (count == Max_Iter)
	{
		r = 0;
		g = 0;
		b = 0;
	}
	else if (count > 0.8 * Max_Iter && count <= Max_Iter - 1)
	{
		r = 155;
		g = 155;
		b = 255;
	}
	else if (count > 0.6 * Max_Iter && count <= 0.8 * Max_Iter)
	{
		r = 255;
		g = 155;
		b = 155;
	}
	else if (count > 0.4 * Max_Iter && count <= 0.6 * Max_Iter)
	{
		r = 255;
		g = 255;
		b = 0;
	}
	else if (count > 0.2 * Max_Iter && count <= 0.4 * Max_Iter)
	{
		r = 255;
		g = 0;
		b = 255;
	}
	else if (count <= 0.2 * Max_Iter)
	{
		r = 255;
		g = 0;
		b = 0;
	}
}

Vector2f ComplexPlane::mapPixeltoCoords(Vector2i mousePixel)
{
	float x = static_cast<float>(mousePixel.x) / pixelSize.x;
	float y = static_cast<float>(mousePixel.y) / pixelSize.y;

	float r = x * planeSize.x + (planeCenter.x - planeSize.x / 2.0f);
	float i = y * planeSize.y + (planeCenter.y - planeSize.y / 2.0f);

	return Vector2f(r, i);
}