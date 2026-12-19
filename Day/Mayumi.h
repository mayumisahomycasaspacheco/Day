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
};

Mayumi::Mayumi(int ancho_ventana, int alto_ventana, Bitmap^ sprite_mayumi)
{
	this->sprite_mayumi = sprite_mayumi;
	escala = 1;
	ancho = sprite_mayumi->Width / 4;
	alto = sprite_mayumi->Height / 4;
	velocidad = 8;
	fila = 0;
	columna = 0;
	contador = 0;
	dx = 0;
	dy = 0;
	direccion = Direccion::Ninguna;
}

Mayumi::~Mayumi()
{
	//Destructor vacio
}

void Mayumi::dibujar(Graphics^ graphics)
{
	Rectangle origen = Rectangle(columna * ancho, fila * alto, ancho, alto);
	Rectangle destino = Rectangle(x, y, ancho * escala, alto * escala);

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

	if (x + ancho * escala > ancho_ventana)
	{
		x = ancho_ventana - ancho * escala;
	}

	if (y + alto * escala > ancho_ventana)
	{
		y = alto_ventana - alto * escala;
	}

	if (dx != 0 || dy != 0)
	{
		contador = contador + 1;

		if (contador >= 4)
		{
			contador = 0;
			columna = columna + 1;

			if (columna > 3)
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