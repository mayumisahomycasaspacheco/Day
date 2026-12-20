#pragma once
#include "Ruben.h"
#include "Carta.h"

using namespace System;
using namespace System::Drawing;

ref class Controladora2
{
private:
	Ruben^ ruben;
	Carta^ carta;
	Bitmap^ sprite_ruben;
	Bitmap^ sprite_carta;
	Bitmap^ sprite_corazon;
	System::Drawing::Font^ fuente_papel;
	System::Drawing::Font^ fuente_aviso;
	String^ texto_final;

	int ancho_ventana, alto_ventana;
	int fase;
	int contador;
	bool carta_activa;

public:
	Controladora2(int ancho_ventana, int alto_ventana);
	~Controladora2();

	void dibujar(Graphics^ graphics);
	void dibujar_papel(Graphics^ graphics);
	void mover();
	bool termino();
};

Controladora2::Controladora2(int ancho_ventana, int alto_ventana)
{
	this->ancho_ventana = ancho_ventana;
	this->alto_ventana = alto_ventana;

	sprite_ruben = gcnew Bitmap("sprites/Sprite-0005.png");
	sprite_carta = gcnew Bitmap("sprites/Sprite-0006.png");
	sprite_corazon = gcnew Bitmap("sprites/Sprite-0002.png");

	int x_ruben = ancho_ventana / 2 - (sprite_ruben->Width / 3 * 4) / 2;
	int y_ruben = alto_ventana * 6 / 10;

	ruben = gcnew Ruben(x_ruben, y_ruben, sprite_ruben);
	ruben->cambiar_estado(1);

	carta = gcnew Carta(ancho_ventana / 2 - (sprite_carta->Width / 2 * 3) / 2, -60, y_ruben, sprite_carta);

	fuente_papel = gcnew System::Drawing::Font("Segoe Script", 30, FontStyle::Bold);
	fuente_aviso = gcnew System::Drawing::Font("Consolas", 14, FontStyle::Bold);
	texto_final = "I love you three million";

	fase = 0;
	contador = 0;
	carta_activa = true;
}

Controladora2::~Controladora2()
{
	delete sprite_ruben;
	delete sprite_carta;
	delete sprite_corazon;
	delete fuente_papel;
	delete fuente_aviso;
}

void Controladora2::mover()
{
	contador = contador + 1;

	if (fase == 0)
	{
		carta->mover();

		if (carta->area_colision().IntersectsWith(ruben->area_recepcion()))
		{
			carta_activa = false;
			ruben->cambiar_estado(2);
			fase = 1;
			contador = 0;
		}
	}

	else if (fase == 1)
	{
		if (contador >= 40)
		{
			fase = 2;
			contador = 0;
		}
	}

	else if (fase == 2)
	{
		if (contador >= 15)
		{
			fase = 3;
			contador = 0;
		}
	}

	else if (fase == 3)
	{
		if (contador / 4 >= texto_final->Length)
		{
			fase = 4;
			contador = 0;
		}
	}
}

bool Controladora2::termino()
{
	return fase == 4;
}

void Controladora2::dibujar(Graphics^ graphics)
{
	graphics->InterpolationMode = System::Drawing::Drawing2D::InterpolationMode::NearestNeighbor;
	graphics->PixelOffsetMode = System::Drawing::Drawing2D::PixelOffsetMode::Half;

	ruben->dibujar_sprite_ruben(graphics);

	if (carta_activa)
	{
		carta->dibujar_sprite_carta(graphics);
	}

	if (fase >= 2)
	{
		dibujar_papel(graphics);
	}
}

void Controladora2::dibujar_papel(Graphics^ graphics)
{
	int opacidad = 120;
	double factor = 1.0;

	if (fase == 2)
	{
		opacidad = contador * 8;
		factor = contador / 15.0;
	}

	SolidBrush^ oscuro = gcnew SolidBrush(Color::FromArgb(opacidad, 5, 8, 25));
	graphics->FillRectangle(oscuro, 0, 0, ancho_ventana, alto_ventana);
	delete oscuro;

	int ancho_papel = (int)(560 * factor);
	int alto_papel = (int)(300 * factor);
	int centro_x = ancho_ventana / 2;
	int centro_y = alto_ventana / 2 - 30;
	Rectangle papel = Rectangle(centro_x - ancho_papel / 2, centro_y - alto_papel / 2, ancho_papel, alto_papel);

	SolidBrush^ sombra = gcnew SolidBrush(Color::FromArgb(90, 0, 0, 0));
	SolidBrush^ hoja = gcnew SolidBrush(Color::FromArgb(222, 210, 186));
	Pen^ borde = gcnew Pen(Color::FromArgb(222, 210, 186), 3);

	graphics->FillRectangle(sombra, papel.X + 8, papel.Y + 8, papel.Width, papel.Height);
	graphics->FillRectangle(hoja, papel);
	graphics->DrawRectangle(borde, papel);

	delete sombra;
	delete hoja;
	delete borde;

	if (fase < 3)
	{
		return;
	}

	int letras = texto_final->Length;

	if (fase == 3)
	{
		letras = contador / 4;
	}

	SizeF medida = graphics->MeasureString(texto_final, fuente_papel);
	float texto_x = centro_x - medida.Width / 2;
	float texto_y = centro_y - medida.Height / 2 - 15;

	SolidBrush^ tinta = gcnew SolidBrush(Color::FromArgb(70, 55, 100));
	graphics->DrawString(texto_final->Substring(0, letras), fuente_papel, tinta, texto_x, texto_y);
	delete tinta;

	if (fase == 4)
	{
		int ancho_c = sprite_corazon->Width / 2;
		int alto_c = sprite_corazon->Height;
		int flota = (int)(4.0 * Math::Sin(contador * 0.15));
		Rectangle origen = Rectangle(0, 0, ancho_c, alto_c);
		Rectangle destino = Rectangle(centro_x - ancho_c * 4 / 2, centro_y + 55 + flota, ancho_c * 4, alto_c * 4);
		graphics->DrawImage(sprite_corazon, destino, origen, GraphicsUnit::Pixel);

		if (contador > 30)
		{
			SolidBrush^ texto_aviso = gcnew SolidBrush(Color::White);
			String^ aviso = "Press Enter to go back to the menu";
			SizeF medida_aviso = graphics->MeasureString(aviso, fuente_aviso);
			graphics->DrawString(aviso, fuente_aviso, texto_aviso, centro_x - medida_aviso.Width / 2, (float)(alto_ventana - 60));
			delete texto_aviso;
		}
	}
}