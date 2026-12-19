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