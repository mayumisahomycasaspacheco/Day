#pragma once
using namespace System;
using namespace System::Drawing;

ref class Carta
{
private:
	int x, y;
	int x_base;
	int y_inicio;
	int y_final;
	int ancho, alto;
	Bitmap^ sprite_carta;
	int escala;
	int columna;
	int contador;
	int tiempo;
	int dy;
	double angulo;
public:
	Carta(int x_base, int y_inicio, int y_final, Bitmap^ sprite_carta);
	~Carta();

	void dibujar_sprite_carta(Graphics^ graphics);
	void mover();

	Rectangle area_colision();
};

Carta::Carta(int x_base, int y_inicio, int y_final, Bitmap^ sprite_carta)
{
	this->x_base = x_base;
	this->y_inicio = y_inicio;
	this->y_final = y_final;
	this->sprite_carta = sprite_carta;

	escala = 3;
	ancho = sprite_carta->Width / 2;
	alto = sprite_carta->Height / 1;
	columna = 0;
	contador = 0;
	tiempo = 0;
	dy = 4;
	angulo = 0;

	x = x_base;
	y = y_inicio;
}

Carta::~Carta()
{
	//Destructor vacio
}

void Carta::dibujar_sprite_carta(Graphics^ graphics)
{
	int ancho_dibujo = ancho * escala;
	int alto_dibujo = alto * escala;

	Rectangle origen = Rectangle(columna * ancho, 0, ancho, alto);
	Rectangle destino = Rectangle(-ancho_dibujo / 2, -alto_dibujo / 2, ancho_dibujo, alto_dibujo);

	graphics->InterpolationMode = System::Drawing::Drawing2D::InterpolationMode::NearestNeighbor;
	graphics->PixelOffsetMode = System::Drawing::Drawing2D::PixelOffsetMode::Half;

	System::Drawing::Drawing2D::GraphicsState^ estado = graphics->Save();
	graphics->TranslateTransform((float)(x + ancho_dibujo / 2), (float)(y + alto_dibujo / 2));
	graphics->RotateTransform((float)angulo);
	graphics->DrawImage(sprite_carta, destino, origen, GraphicsUnit::Pixel);
	graphics->Restore(estado);
}

void Carta::mover()
{
	tiempo = tiempo + 1;
	y = y + dy;

	double progreso = (double)(y - y_inicio) / (double)(y_final - y_inicio);

	if (progreso > 1.0)
	{
		progreso = 1.0;
	}

	double amplitud = 90.0 * (1.0 - progreso);

	x = x_base + (int)(amplitud * Math::Sin(tiempo * 0.1));
	angulo = amplitud * 0.25 * Math::Cos(tiempo * 0.1);

	contador = contador + 1;

	if (contador >= 8)
	{
		contador = 0;
		columna = columna + 1;

		if (columna > 1)
		{
			columna = 0;
		}
	}
}

Rectangle Carta::area_colision()
{
	return Rectangle(x, y, ancho * escala, alto * escala);
}