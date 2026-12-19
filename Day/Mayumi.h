#pragma once
#include "Direccion.h"
using namespace System;
using namespace System::Drawing;

ref class Mayumi
{
private:
	int x, y;
	int dx, dy;
	int ancho, alto;
	int escala;
	int velocidad;
	int fila, columna;
	int contador;
	Bitmap^ sprite_mayumi;
	Direccion direccion;
public:
	Mayumi(int ancho_ventana, int alto_ventana, Bitmap^ sprite_mayumi);
	~Mayumi();

	void dibujar(Graphics^ graphics);
	void mover(int ancho_ventana, int alto_ventana);
	void cambiar_direccion(Direccion nueva_direccion);

	Direccion direccion_actual();
	Rectangle area_captura();
};

Mayumi::Mayumi(int ancho_ventana, int alto_ventana, Bitmap^ sprite_mayumi)
{
	this->sprite_mayumi = sprite_mayumi;
	escala = 3;
	ancho = sprite_mayumi->Width / 3;
	alto = sprite_mayumi->Height / 4;
	velocidad = 6;
	fila = 0;
	columna = 0;
	contador = 0;
	dx = 0;
	dy = 0;
	direccion = Direccion::Ninguna;

	x = 60;
	y = alto_ventana / 2 - (alto * escala) / 2;
}

Mayumi::~Mayumi()
{
	//Destructor vacio
}

void Mayumi::dibujar(Graphics^ graphics)
{
	Rectangle origen = Rectangle(columna * ancho, fila * alto, ancho, alto);
	Rectangle destino = Rectangle(x, y, ancho * escala, alto * escala);

	graphics->InterpolationMode = System::Drawing::Drawing2D::InterpolationMode::NearestNeighbor;
	graphics->PixelOffsetMode = System::Drawing::Drawing2D::PixelOffsetMode::Half;

	graphics->DrawImage(sprite_mayumi, destino, origen, GraphicsUnit::Pixel);
}

void Mayumi::cambiar_direccion(Direccion nueva_direccion)
{
	direccion = nueva_direccion;

	if (direccion == Direccion::Abajo)
	{
		dx = 0;
		dy = velocidad;
		fila = 0;
	}

	else if (direccion == Direccion::Izquierda)
	{
		dx = -velocidad;
		dy = 0;
		fila = 1;
	}

	else if (direccion == Direccion::Derecha)
	{
		dx = velocidad;
		dy = 0;
		fila = 2;
	}

	else if (direccion == Direccion::Arriba)
	{
		dx = 0;
		dy = -velocidad;
		fila = 3;
	}

	else
	{
		dx = 0;
		dy = 0;
	}
}

void Mayumi::mover(int ancho_ventana, int alto_ventana)
{
	x = x + dx;
	y = y + dy;

	if (x < 0)
	{
		x = 0;
	}

	if (x + ancho * escala > ancho_ventana)
	{
		x = ancho_ventana - ancho * escala;
	}

	if (y < 0)
	{
		y = 0;
	}

	if (y + alto * escala > alto_ventana)
	{
		y = alto_ventana - alto * escala;
	}

	if (dx != 0 || dy != 0)
	{
		contador = contador + 1;

		if (contador >= 5)
		{
			contador = 0;
			columna = columna + 1;

			if (columna > 2)
			{
				columna = 0;
			}
		}
	}

	else
	{
		contador = 0;
		columna = 0;
	}
}

Direccion Mayumi::direccion_actual()
{
	return direccion;
}

Rectangle Mayumi::area_captura()
{
	int margen_x = (ancho * escala) / 5;
	int margen_y = (alto * escala) / 4;

	return Rectangle(x + margen_x, y + margen_y, ancho * escala - margen_x * 2, alto * escala - margen_y);
}