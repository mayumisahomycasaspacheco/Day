#pragma once
#include "Mayumi.h"
#include "Corazon.h"
#include "Buzon.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Collections::Generic;

ref class Controladora
{
private:
	Mayumi^ mayumi;
	Buzon^ buzon;
	List<Corazon^>^ corazones;
	Bitmap^ sprite_mayumi;
	Bitmap^ sprite_corazon;
	Bitmap^ sprite_buzon;
	Random^ azar;

	int ancho_ventana, alto_ventana;
	int total_corazones;
public:
	Controladora(int ancho_ventana, int alto_ventana);
	~Controladora();

	void crear_corazones();
	void dibujar(Graphics^ graphics);
	void mover();
	Direccion direccion_mayumi();
	void cambiar_direccion_mayumi(Direccion direccion);
};

Controladora::Controladora(int ancho_ventana, int alto_ventana)
{
	this->ancho_ventana = ancho_ventana;
	this->alto_ventana = alto_ventana;

	sprite_mayumi = gcnew Bitmap("sprites/Sprite-0001.png");
	sprite_corazon = gcnew Bitmap("sprites/Sprite-0002.png");
	sprite_buzon = gcnew Bitmap("sprites/Sprite-0003.png");
	
	mayumi = gcnew Mayumi(ancho_ventana, alto_ventana, sprite_mayumi);
	buzon = gcnew Buzon(ancho_ventana - 140, alto_ventana / 2 - 30, sprite_buzon);
	corazones = gcnew List<Corazon^>();
	azar = gcnew Random();
	total_corazones = 10;

	crear_corazones();
}

Controladora::~Controladora()
{
	delete sprite_mayumi;
	delete sprite_corazon;
	delete sprite_buzon;
}

void Controladora::crear_corazones()
{
	Rectangle zona_inicio = Rectangle(0, alto_ventana / 2 - 100, 180, 200);

	for (int i = 0; i < total_corazones; i++)
	{
		bool valido = false;
		Rectangle area;
		int x = 0;
		int y = 0;

		while (!valido)
		{
			x = azar->Next(20, ancho_ventana - sprite_corazon->Width / 2 * 3 - 20);
			y = azar->Next(90, alto_ventana - sprite_corazon->Height * 3 - 20);
			area = Rectangle(x, y, sprite_corazon->Width / 2 * 3, sprite_corazon->Height * 3);

			valido = true;
		}

		corazones->Add(gcnew Corazon(x, y, sprite_corazon));
	}
}

void Controladora::dibujar(Graphics^ graphics)
{
	graphics->InterpolationMode = System::Drawing::Drawing2D::InterpolationMode::NearestNeighbor;
	graphics->PixelOffsetMode = System::Drawing::Drawing2D::PixelOffsetMode::Half;

	buzon->dibujar_sprite_buzon(graphics);

	for (int i = 0; i < corazones->Count; i++)
	{
		corazones[i]->dibujar_sprite_corazon(graphics);
	}

	mayumi->dibujar(graphics);
}

void Controladora::cambiar_direccion_mayumi(Direccion direccion)
{
	mayumi->cambiar_direccion(direccion);
}

Direccion Controladora::direccion_mayumi()
{
	return mayumi->direccion_actual();
}

void Controladora::mover()
{
	mayumi->mover(ancho_ventana, alto_ventana);

	for (int i = 0; i < corazones->Count; i++)
	{
		corazones[i]->animar();
	}
}