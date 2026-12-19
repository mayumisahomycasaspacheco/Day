#pragma once
using namespace System;
using namespace System::Drawing;

ref class Buzon
{
private:
	int x, y;
	int ancho, alto;
	Bitmap^ sprite_buzon;
	int escala;
	Rectangle zona_entrega;
public:
	Buzon(int x, int y, Bitmap^ sprite_buzon);
	~Buzon();

	void dibujar_sprite_buzon(Graphics^ graphics);

	Rectangle area_entrega();
};

Buzon::Buzon(int x, int y, Bitmap^ sprite_buzon)
{
	this->x = x;
	this->y = y;
	this->sprite_buzon = sprite_buzon;

	escala = 3;
	ancho = sprite_buzon->Width;
	alto = sprite_buzon->Height;

	zona_entrega = Rectangle(x - 40, y - 30, ancho * escala + 80, alto * escala + 60);
}

Buzon::~Buzon()
{
	//Destructor vacio
}

void Buzon::dibujar_sprite_buzon(Graphics^ graphics)
{
	SolidBrush^ relleno = gcnew SolidBrush(Color::FromArgb(60, 255, 225, 140));
	Pen^ borde = gcnew Pen(Color::FromArgb(170, 255, 225, 140), 2);
	borde->DashStyle = System::Drawing::Drawing2D::DashStyle::Dash;

	graphics->FillRectangle(relleno, zona_entrega);
	graphics->DrawRectangle(borde, zona_entrega);

	delete relleno;
	delete borde;

	Rectangle origen = Rectangle(0, 0, ancho, alto);
	Rectangle destino = Rectangle(x, y, ancho * escala, alto * escala);

	graphics->InterpolationMode = System::Drawing::Drawing2D::InterpolationMode::NearestNeighbor;
	graphics->PixelOffsetMode = System::Drawing::Drawing2D::PixelOffsetMode::Half;

	graphics->DrawImage(sprite_buzon, destino, origen, GraphicsUnit::Pixel);
}

Rectangle Buzon::area_entrega()
{
	return zona_entrega;
}