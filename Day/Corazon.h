#pragma once
using namespace System;
using namespace System::Drawing;

ref class Corazon
{
private:
	int x, y;
	int ancho, alto;
	Bitmap^ sprite_corazon;
	int escala;
	int columna;
	int contador;
public:
	Corazon(int x, int y, Bitmap^ sprite_corazon);
	~Corazon();

	void dibujar_sprite_corazon(Graphics^ graphics);
	void animar();

	void dibujar_sprite_corazon(Graphics^ graphics);
	void animar();

	Rectangle area_colision();
};

Corazon::Corazon(int x, int y, Bitmap^ sprite_corazon)
{
	this->x = x;
	this->y = y;
	this->sprite_corazon = sprite_corazon;

	escala = 3;
	ancho = sprite_corazon->Width / 2;
	alto = sprite_corazon->Height / 1;
	columna = 0;
	contador = 0;
}

Corazon::~Corazon()
{
	//Destructor vacio
}

void Corazon::dibujar_sprite_corazon(Graphics^ graphics)
{
	Rectangle origen = Rectangle(columna * ancho, 0, ancho, alto);
	Rectangle destino = Rectangle(x, y, ancho * escala, alto * escala);

	graphics->InterpolationMode = System::Drawing::Drawing2D::InterpolationMode::NearestNeighbor;
	graphics->PixelOffsetMode = System::Drawing::Drawing2D::PixelOffsetMode::Half;

	graphics->DrawImage(sprite_corazon, destino, origen, GraphicsUnit::Pixel);
}

void Corazon::animar()
{
	contador = contador + 1;

	if (contador >= 12)
	{
		contador = 0;
		columna = columna + 1;

		if (columna > 1)
		{
			columna = 0;
		}
	}
}

Rectangle Corazon::area_colision()
{
	return Rectangle(x, y, ancho * escala, alto * escala);
}