#pragma once
using namespace System;
using namespace System::Drawing;

ref class Ruben
{
private:
	int x, y;
	int ancho, alto;
	Bitmap^ sprite_ruben;
	int escala;
	int columna;
public:
	Ruben(int x, int y, Bitmap^ sprite_ruben);
	~Ruben();

	void dibujar_sprite_ruben(Graphics^ graphics);
	void cambiar_estado(int nueva_columna);

	Rectangle area_recepcion();
};

Ruben::Ruben(int x, int y, Bitmap^ sprite_ruben)
{
	this->x = x;
	this->y = y;
	this->sprite_ruben = sprite_ruben;

	escala = 4;
	ancho = sprite_ruben->Width / 3;
	alto = sprite_ruben->Height / 1;
	columna = 0;
}

Ruben::~Ruben()
{
	//Destructor vacio
}

void Ruben::dibujar_sprite_ruben(Graphics^ graphics)
{
	Rectangle origen = Rectangle(columna * ancho, 0, ancho, alto);
	Rectangle destino = Rectangle(x, y, ancho * escala, alto * escala);

	graphics->InterpolationMode = System::Drawing::Drawing2D::InterpolationMode::NearestNeighbor;
	graphics->PixelOffsetMode = System::Drawing::Drawing2D::PixelOffsetMode::Half;
	graphics->DrawImage(sprite_ruben, destino, origen, GraphicsUnit::Pixel);
}

void Ruben::cambiar_estado(int nueva_columna)
{
	columna = nueva_columna;
}

Rectangle Ruben::area_recepcion()
{
	return Rectangle(x, y + 11 * escala, ancho * escala, 6 * escala);
}