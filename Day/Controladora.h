#pragma once
#include "Mayumi.h"

using namespace System;
using namespace System::Drawing;

ref class Controladora
{
private:
	Mayumi^ mayumi;
	Bitmap^ sprite_mayumi;

	int ancho_ventana, alto_ventana;
public:
	Controladora(int ancho_ventana, int alto_ventana);
	~Controladora();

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
	mayumi = gcnew Mayumi(ancho_ventana, alto_ventana, sprite_mayumi);
}

Controladora::~Controladora()
{
	delete sprite_mayumi;
}

void Controladora::dibujar(Graphics^ graphics)
{
	graphics->InterpolationMode = System::Drawing::Drawing2D::InterpolationMode::NearestNeighbor;
	graphics->PixelOffsetMode = System::Drawing::Drawing2D::PixelOffsetMode::Half;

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
}